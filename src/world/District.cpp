#include "world/District.hpp"
#include <algorithm>
std::array<Vec, 4> Block::corners(float margin) const {
  auto h = half + Vec{margin, margin};
  return {world({-h.x, -h.y}), world({h.x, -h.y}), world(h),
          world({-h.x, h.y})};
}
District::District() {
  auto add = [&](float x, float y, float w, float d, float angle, float h,
                 Form form = Form::Gable) {
    blocks.push_back(
        {{x, y}, {w / 2, d / 2}, {std::cos(angle), std::sin(angle)}, h, form});
  };
  // Quay, station road, merchants' court and the two residential crescents.
  add(-19, -18, 12, 7, -.32f, 7.3f);
  add(-6, -22, 9, 6, -.32f, 6.3f);
  add(7, -22, 10, 7, -.32f, 7.2f);
  add(20, -19, 9, 8, .15f, 6.4f);
  add(-18, -7, 11, 5, -.32f, 6.2f);
  add(-5, -11, 9, 5, -.32f, 6.7f);
  add(10, -10, 6, 9, .15f, 7.3f);
  add(21, -6, 7, 10, .15f, 6.5f, Form::Flat);
  add(-21, 7, 7, 10, .08f, 7.2f);
  add(-12, 6, 6, 5, .08f, 6.1f);
  add(-17, 20, 12, 6, .08f, 6.9f);
  add(-3, 18, 8, 9, -.10f, 7.3f);
  add(6, 8, 2.6f, .68f, 0, .9f, Form::Barrier);
  add(11, 8, 2.6f, .68f, 0, .9f, Form::Barrier);
  add(12, 20, 12, 6, .10f, 6.8f);
  add(23, 13, 5, 10, .10f, 6.2f);
  add(-32, -12, 6, 10, -.32f, 7);
  add(-31, 3, 7, 8, .08f, 6.7f);
  add(-31, 18, 7, 9, .18f, 7);
  add(-20, 33, 8, 7, .25f, 7);
  add(-5, 32, 9, 7, -.1f, 6.8f);
  add(10, 32, 8, 6, .1f, 7);
  add(26, 29, 9, 6, .28f, 7.2f);
  add(34, 13, 6, 10, .16f, 6.4f);
  add(33, -6, 7, 8, .15f, 7.2f);
  add(32, -23, 6, 9, .16f, 7);
  add(16, -33, 9, 6, -.27f, 6.6f);
  add(0, -33, 9, 6, -.32f, 7);
  add(-18, -33, 11, 6, -.32f, 7);
  add(-32, -30, 6, 8, -.3f, 6.3f);

  // Group neighbouring footprints and a few surveyed lot corners into lots.
  auto lot = [&](std::initializer_list<int> houses,
                 std::initializer_list<Vec> garden, float walk) {
    std::vector<Vec> points(garden);
    for (int id : houses) {
      auto corners = blocks[id].corners();
      points.insert(points.end(), corners.begin(), corners.end());
    }
    parcels.push_back({std::move(points), walk});
  };
  lot({0, 1}, {}, 1.3f);
  lot({2}, {}, 1.5f);
  lot({3}, {}, 1.6f);
  lot({4, 5}, {{-14, -3.5f}, {-1, -9}}, 1.35f);
  lot({6, 7}, {{9, -2.7f}, {14, 1.6f}, {20, .2f}}, 1.4f);
  lot({8, 9}, {{-10, 9.6f}}, 1.45f);
  lot({10}, {}, 1.5f);
  lot({11}, {{-5, 11.8f}, {.8f, 12}}, 1.3f);
  lot({14, 15}, {{14, 11.8f}, {18, 9.2f}}, 1.6f);
  for (int i = 16; i < 30; ++i)
    lot({i}, {}, 1.45f);

  add(plaza.x, plaza.y, .95f, .95f, .12f, 2.2f, Form::Monument);
  for (int i = 0; i < 6; ++i) {
    float t = i * 1.047198f;
    add(plaza.x + 2.65f * std::cos(t), plaza.y + 2.65f * std::sin(t), .18f,
        .18f, 0, .76f, Form::Bollard);
  }
  add(14, -.3f, .38f, .38f, 0, 3.3f, Form::Tree);
  add(16, -1.5f, .35f, .35f, 0, 3.6f, Form::Pine);
  add(17.6f, -.85f, 1.8f, .55f, .08f, .88f, Form::Bench);
  add(-11, 9.6f, .38f, .38f, 0, 3.25f, Form::Tree);
  add(-13.2f, 9.7f, 1.8f, .55f, .08f, .88f, Form::Bench);
  add(-4.5f, 12.4f, .38f, .38f, 0, 3.4f, Form::Tree);
  add(14.6f, 12.7f, .38f, .38f, 0, 3.4f, Form::Pine);
  add(-12.6f, -1.6f, 4.35f, 1.78f, -.32f, 1.52f, Form::Car);
  add(4.1f, -12.8f, 4.5f, 1.8f, 1.72f, 1.47f, Form::Car);
  add(3.6f, 24.3f, 4.4f, 1.8f, 1.62f, 1.50f, Form::Car);
}
bool District::free(Vec p, float r) const {
  if (std::abs(p.x) + r >= districtEdge || std::abs(p.y) + r >= districtEdge)
    return false;
  for (auto &b : blocks) {
    Vec q = b.local(p);
    if (std::abs(q.x) <= b.half.x + r && std::abs(q.y) <= b.half.y + r)
      return false;
  }
  return true;
}
static bool clip(float origin, float delta, float extent, float &near,
                 float &far) {
  if (std::abs(delta) < .000001f)
    return std::abs(origin) <= extent;
  float a = (-extent - origin) / delta, b = (extent - origin) / delta;
  if (a > b)
    std::swap(a, b);
  near = std::max(near, a);
  far = std::min(far, b);
  return near <= far;
}
float District::trace(Vec from, Vec to, float margin) const {
  float hit = 1;
  for (auto &b : blocks) {
    Vec p = b.local(from), d = b.local(to) - p;
    float near = 0, far = hit;
    if (clip(p.x, d.x, b.half.x + margin, near, far) &&
        clip(p.y, d.y, b.half.y + margin, near, far))
      hit = near;
  }
  return hit;
}
Vec District::move(Vec from, Vec delta) const {
  auto clear = [&](Vec p) {
    return free(p) && trace(from, p, bodyRadius) >= 1;
  };
  if (clear(from + delta))
    return from + delta;
  // Slide along the actual facade, including rotated blocks.
  for (auto &b : blocks) {
    Vec q = b.local(from + delta);
    if (std::abs(q.x) > b.half.x + bodyRadius ||
        std::abs(q.y) > b.half.y + bodyRadius)
      continue;
    Vec local = b.local(from);
    Vec tangent = std::abs(local.x) > b.half.x + bodyRadius ? b.side() : b.axis;
    Vec slide = from + tangent * dot(delta, tangent);
    if (clear(slide))
      return slide;
  }
  Vec x = from + Vec{delta.x, 0}, y = from + Vec{0, delta.y};
  if (clear(x) && delta.x != 0)
    return x;
  return clear(y) ? y : from;
}
