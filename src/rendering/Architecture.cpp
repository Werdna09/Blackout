#include "rendering/Architecture.hpp"
#include <algorithm>
#include <cmath>

Vector3 elevated(Vec p, float height) { return {p.x, height, p.y}; }
namespace {
constexpr Color outline{76, 74, 74, 255}, roof{246, 244, 241, 255},
    wall{226, 223, 220, 255}, shade{193, 190, 188, 255};
using Ring = std::array<Vector3, 4>;
void face(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color color) {
  DrawTriangle3D(a, b, c, color);
  DrawTriangle3D(a, c, d, color);
}
void edge(Vector3 a, Vector3 b) {
  // Small offset toward the eye keeps coplanar ink stable at roof joints.
  for (auto p : {&a, &b}) {
    p->x += .006f;
    p->y += .006f;
    p->z += .006f;
  }
  DrawLine3D(a, b, outline);
}
Ring ring(const Block &b, float z, float sx = 1, float sy = 1,
          Vec offset = {}) {
  Ring r;
  auto corners = b.corners();
  for (int i = 0; i < 4; ++i) {
    Vec p = b.local(corners[i]);
    r[i] = elevated(b.world({p.x * sx + offset.x, p.y * sy + offset.y}), z);
  }
  return r;
}
void shell(const Ring &a, const Ring &b, Color top, Color front, Color side,
           bool ink) {
  for (int i = 0; i < 4; ++i) {
    int j = (i + 1) % 4;
    // Classify each world-space normal under one fixed light (from -X).
    float dx = a[j].x - a[i].x, dz = a[j].z - a[i].z;
    face(a[i], a[j], b[j], b[i], dz + .18f * dx > 0 ? side : front);
    if (ink) {
      edge(a[i], b[i]);
      edge(a[i], a[j]);
    }
  }
  face(b[0], b[1], b[2], b[3], top);
  if (ink)
    for (int i = 0; i < 4; ++i)
      edge(b[i], b[(i + 1) % 4]);
}
void prism(const Block &base, Vec offset, Vec half, float bottom, float top,
           Color lid, Color light, Color dark, bool ink = true) {
  Block part{base.world(offset), half, base.axis, top};
  shell(ring(part, bottom), ring(part, top), lid, light, dark, ink);
}
void house(const Block &b) {
  // Run the ridge along the long axis. Heights are measured to the ridge.
  if (b.form == Form::Flat) {
    shell(ring(b, 0), ring(b, b.height), roof, wall, shade, true);
  } else {
    float rise = std::min(2.35f, b.half.y * .7f);
    float eaves = b.height - rise;
    auto r = ring(b, eaves);
    shell(ring(b, 0), r, roof, wall, shade, true);
    Vector3 left = elevated(b.world({-b.half.x, 0}), b.height);
    Vector3 right = elevated(b.world({b.half.x, 0}), b.height);
    Color slope{232, 229, 226, 255};
    bool firstLit = b.side().x + .18f * b.side().y >= 0;
    face(r[0], r[1], right, left, firstLit ? roof : slope);
    face(left, right, r[2], r[3], firstLit ? slope : roof);
    DrawTriangle3D(r[0], left, r[3],
                   -b.axis.x + .18f * b.axis.y > 0 ? shade : wall);
    DrawTriangle3D(r[1], right, r[2],
                   b.axis.x - .18f * b.axis.y > 0 ? shade : wall);
    edge(left, right);
    edge(left, r[0]);
    edge(left, r[3]);
    edge(right, r[1]);
    edge(right, r[2]);
  }
  Vec at{b.half.x * .43f, -.21f};
  prism(b, at, {.19f, .24f}, b.height - .65f, b.height + .68f, roof, wall,
        shade);
  prism(b, at, {.09f, .14f}, b.height + .685f, b.height + .69f, outline,
        outline, outline, false);
}
void tree(const Block &b) {
  DrawCylinderEx(elevated(b.center), elevated(b.center, b.height * .72f),
                 b.half.x, b.half.x * .72f, 10, outline);
  if (b.form == Form::Pine) {
    auto root = elevated(b.center, b.height * .22f);
    auto tip = elevated(b.center, b.height);
    for (int i = 0; i < 5; ++i) {
      float a = i * 2 * PI / 5, end = a + 2 * PI / 5;
      auto corner = [&](float t) {
        return Vector3{root.x + .78f * std::cos(t), root.y,
                       root.z + .78f * std::sin(t)};
      };
      auto p = corner(a), q = corner(end);
      DrawTriangle3D(tip, p, q, i % 2 ? shade : wall);
      edge(tip, p);
      edge(p, q);
    }
  } else {
    float radius = .89f;
    Vector3 mid = elevated(b.center, b.height - radius);
    for (int lat = 0; lat < 10; ++lat) {
      float a = -PI / 2 + PI * lat / 10, beta = a + PI / 10;
      auto sphere = [&](float angle, float phi) {
        return Vector3{mid.x + radius * std::cos(angle) * std::cos(phi),
                       mid.y + radius * std::sin(angle),
                       mid.z + radius * std::cos(angle) * std::sin(phi)};
      };
      for (int j = 0; j < 20; ++j) {
        float u = 2 * PI * j / 20, v = u + 2 * PI / 20;
        float light =
            std::clamp(.8f * std::sin(a) - .52f * std::cos(a) * std::cos(u) -
                           .24f * std::cos(a) * std::sin(u),
                       -.7f, .5f);
        unsigned char tone = static_cast<unsigned char>(221 + light * 42);
        face(sphere(a, u), sphere(a, v), sphere(beta, v), sphere(beta, u),
             {tone, tone, tone, 255});
      }
    }
    // Ink the silhouette in the plane perpendicular to the orthographic eye.
    for (int i = 0; i < 48; ++i) {
      auto silhouette = [&](float a) {
        float x = std::cos(a) * radius, y = std::sin(a) * radius;
        return Vector3{mid.x + .7071068f * (x - .6f * y), mid.y + .8f * y,
                       mid.z + .7071068f * (-x - .6f * y)};
      };
      edge(silhouette(i * 2 * PI / 48), silhouette((i + 1) * 2 * PI / 48));
    }
  }
}
void car(const Block &b) {
  Color glass{93, 94, 95, 255};
  for (float x : {-.62f, .62f})
    for (float y : {-.86f, .86f}) {
      Vec p = b.world({x * b.half.x, y * b.half.y});
      DrawCylinderEx(elevated(p - b.side() * .10f, .34f),
                     elevated(p + b.side() * .10f, .34f), .31f, .31f, 12,
                     outline);
    }
  shell(ring(b, .30f, .94f, .95f), ring(b, .81f), wall, wall, shade, true);
  shell(ring(b, .82f, .67f, .94f), ring(b, b.height, .42f, .80f, {-.18f, 0}),
        roof, glass, glass, true);
  for (float sign : {-1.f, 1.f}) {
    edge(elevated(b.world({0, sign * b.half.y * .94f}), .82f),
         elevated(b.world({-.18f, sign * b.half.y * .8f}), b.height));
  }
}
} // namespace
void drawStructure(const Block &b) {
  switch (b.form) {
  case Form::Flat:
  case Form::Gable: {
    Block oriented = b;
    if (b.half.y > b.half.x) {
      oriented.axis = b.side();
      std::swap(oriented.half.x, oriented.half.y);
    }
    house(oriented);
    break;
  }
  case Form::Car:
    car(b);
    break;
  case Form::Tree:
  case Form::Pine:
    tree(b);
    break;
  case Form::Bollard:
    shell(ring(b, 0), ring(b, b.height, .85f, .85f), wall, shade, outline,
          true);
    break;
  case Form::Barrier:
    shell(ring(b, 0), ring(b, b.height, .92f, .55f), roof, wall, shade, true);
    for (float x : {-.58f, .58f})
      prism(b, {x * b.half.x, 0}, {.10f, .06f}, b.height, b.height + .025f,
            outline, shade, shade, false);
    break;
  case Form::Bench:
    for (float x : {-.7f, .7f})
      prism(b, {x * b.half.x, 0}, {.065f, .20f}, 0, .45f, shade, outline, shade,
            false);
    prism(b, {}, {b.half.x, b.half.y}, .42f, .52f, wall, outline, shade);
    prism(b, {0, -.22f}, {b.half.x, .045f}, .53f, .88f, wall, shade, shade);
    break;
  case Form::Monument:
    shell(ring(b, 0), ring(b, .20f), roof, wall, shade, true);
    shell(ring(b, .20f, .7f, .7f), ring(b, .71f, .7f, .7f), roof, wall, shade,
          true);
    shell(ring(b, .71f, .43f, .43f), ring(b, b.height, .14f, .14f), roof, wall,
          shade, true);
    break;
  }
}
