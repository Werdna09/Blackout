#include "rendering/View.hpp"
#include "rendering/Architecture.hpp"
#include "rendering/Figures.hpp"
#include <algorithm>
#include <rlgl.h>
namespace {
constexpr Color asphalt{43, 42, 43, 255}, paving{240, 237, 233, 255},
    kerb{151, 149, 147, 255};
float cross(Vec a, Vec b) { return a.x * b.y - a.y * b.x; }
// A convex lot with a rounded setback gives straight street walls, soft
// corners at junctions, and continuous sidewalks around adjoining houses.
std::vector<Vec> hull(std::vector<Vec> p) {
  std::sort(p.begin(), p.end(),
            [](Vec a, Vec b) { return a.x == b.x ? a.y < b.y : a.x < b.x; });
  std::vector<Vec> result;
  auto append = [&](Vec v, size_t start) {
    while (result.size() >= start + 2 &&
           cross(result.back() - result[result.size() - 2],
                 v - result.back()) <= 0)
      result.pop_back();
    result.push_back(v);
  };
  for (auto v : p)
    append(v, 0);
  size_t start = result.size() - 1;
  for (auto it = p.rbegin() + 1; it != p.rend(); ++it)
    append(*it, start);
  result.pop_back();
  return result;
}
std::vector<Vec> rounded(const std::vector<Vec> &points, float distance) {
  std::vector<Vec> cloud;
  for (auto p : points)
    for (int i = 0; i < 48; ++i) {
      float a = i * 2 * PI / 48;
      cloud.push_back(p + Vec{std::cos(a), std::sin(a)} * distance);
    }
  return hull(std::move(cloud));
}
void fill(const std::vector<Vec> &p, float z, Color color) {
  for (size_t i = 1; i + 1 < p.size(); ++i)
    DrawTriangle3D(elevated(p[0], z), elevated(p[i], z), elevated(p[i + 1], z),
                   color);
}
void rim(const std::vector<Vec> &p, float z, Color color) {
  for (size_t i = 0; i < p.size(); ++i)
    DrawLine3D(elevated(p[i], z), elevated(p[(i + 1) % p.size()], z), color);
}
void disc(Vec p, float radius, float z, Color color) {
  Vec previous = p + Vec{radius, 0};
  for (int i = 1; i <= 48; ++i) {
    float t = i * 2 * PI / 48;
    Vec next = p + Vec{std::cos(t), std::sin(t)} * radius;
    DrawTriangle3D(elevated(p, z), elevated(previous, z), elevated(next, z),
                   color);
    previous = next;
  }
}
void crossing(Vec start, Vec finish) {
  Vec direction = unit(finish - start), side{-direction.y, direction.x};
  float distance = length(finish - start);
  int count = std::max(1, int(distance / .52f));
  for (int i = 0; i < count; ++i) {
    Vec at = start + direction * ((i + .5f) * distance / count);
    Vec a = direction * .13f, b = side * .76f;
    auto p = elevated(at - a - b, .025f), q = elevated(at + a - b, .025f),
         r = elevated(at + a + b, .025f), s = elevated(at - a + b, .025f);
    DrawTriangle3D(p, q, r, paving);
    DrawTriangle3D(p, r, s, paving);
  }
}
} // namespace
DistrictView::DistrictView(const District &map) {
  for (auto &p : map.parcels)
    islands.push_back({rounded(p.boundary, p.sidewalk),
                       rounded(p.boundary, p.sidewalk - .32f)});
  for (auto &b : map.blocks) {
    Vec shift{.34f * b.height, .06f * b.height};
    std::vector<Vec> points;
    for (auto p : b.corners()) {
      points.push_back(p);
      points.push_back(p + shift);
    }
    if (b.form == Form::Tree || b.form == Form::Pine) {
      for (int i = 0; i < 20; ++i) {
        float angle = i * 2 * PI / 20;
        points.push_back(b.center + shift +
                         Vec{std::cos(angle), std::sin(angle)} * .85f);
      }
    }
    shadows.push_back(hull(std::move(points)));
  }
}
void DistrictView::draw(const Game &g, const IsoCamera &c,
                        Texture2D figures) const {
  ClearBackground({211, 209, 206, 255});
  Vector3 target = elevated(c.focus);
  float back = 90 * c.elevationCos * c.diagonal;
  Camera3D eye{{target.x + back, 90 * c.elevationSin, target.z + back},
               target,
               {0, 1, 0},
               GetScreenHeight() / c.pixelsPerMetre,
               CAMERA_ORTHOGRAPHIC};
  BeginMode3D(eye);
  rlDisableBackfaceCulling();
  // Ground layers are painted in order. A billboard's near shoe can extend
  // below its anchor in screen space and must not be clipped by the asphalt.
  rlDisableDepthMask();
  DrawPlane({0, -.02f, 0}, {2 * districtEdge, 2 * districtEdge}, asphalt);
  for (auto &island : islands) {
    fill(island.outer, 0, paving);
    rim(island.inner, .012f, kerb);
    for (size_t i = 0; i < island.inner.size(); ++i) {
      Vec a = island.inner[i],
          d = island.inner[(i + 1) % island.inner.size()] - a;
      float run = length(d);
      if (run < 2)
        continue;
      Vec axis = d * (1 / run), across{axis.y, -axis.x};
      for (float s = 1.7f; s < run - .4f; s += 1.7f) {
        Vec mark = a + axis * s;
        DrawLine3D(elevated(mark, .014f), elevated(mark + across * .31f, .014f),
                   {202, 200, 197, 255});
      }
    }
  }
  // Low planting beds leave a paved diagonal footpath to the park bench.
  fill({{12.2f, -2.2f}, {15.3f, -2.5f}, {14.6f, .85f}, {13.2f, .55f}}, .009f,
       {219, 218, 213, 255});
  fill({{15.5f, -2.45f}, {18.6f, -2.2f}, {18.6f, -1.65f}, {15.2f, .60f}}, .009f,
       {219, 218, 213, 255});
  Vec plaza = g.map.plaza;
  float r = g.map.plazaRadius;
  disc(plaza, r, .006f, paving);
  disc(plaza, r - .22f, .013f, kerb);
  disc(plaza, r - .26f, .020f, paving);
  float inset = r - .32f;
  for (int i = -2; i <= 2; ++i) {
    float u = i * .92f, v = std::sqrt(inset * inset - u * u);
    Color joint{226, 224, 220, 255};
    DrawLine3D(elevated(plaza + Vec{u, -v}, .026f),
               elevated(plaza + Vec{u, v}, .026f), joint);
    DrawLine3D(elevated(plaza + Vec{-v, u}, .026f),
               elevated(plaza + Vec{v, u}, .026f), joint);
  }
  // Crossings join the plaza and park entrances to the opposite sidewalk.
  crossing(plaza + unit({-.2f, -1}) * r, {-5.95f, -6.85f});
  crossing(plaza + unit({.10f, 1}) * r, {-3.4f, 10.65f});
  crossing({16.7f, 2.25f}, {17.5f, 7.8f});
  for (auto &shadow : shadows)
    fill(shadow, .033f, {49, 46, 46, 50});
  auto contact = [](Vec p) {
    Vec tip = p + Vec{.60f, .11f};
    fill({p + Vec{-.18f, -.14f}, tip + Vec{0, -.14f}, tip + Vec{.14f, .03f},
          tip + Vec{.04f, .19f}, p + Vec{-.18f, .17f}},
         .041f, {15, 15, 15, 103});
    disc(p, .24f, .047f, {18, 18, 18, 100});
  };
  for (auto &w : g.walkers)
    contact(w.pos);
  contact(g.player.pos);
  DrawCircle3D(elevated(g.player.pos, .052f), .52f, {1, 0, 0}, 90,
               {233, 231, 228, 230});
  rlDrawRenderBatchActive();
  rlEnableDepthMask();
  for (auto &b : g.map.blocks)
    drawStructure(b);
  drawFigures(g, figures);
  rlDrawRenderBatchActive();
  rlEnableBackfaceCulling();
  EndMode3D();
}
