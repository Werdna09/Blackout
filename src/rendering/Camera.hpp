#pragma once
#include "core/Vec.hpp"

// 1 unit = 1 metre. The ground axes sit 45 degrees to screen right.
// sin(elevation) = 3/5 gives an orthonormal 3-4-5 camera basis.
struct IsoCamera {
  Vec focus, center;
  static constexpr float pixelsPerMetre = 24.f;
  static constexpr float diagonal = .70710678f;
  static constexpr float elevationSin = .6f, elevationCos = .8f;
  static constexpr float scaleX = pixelsPerMetre * diagonal;
  static constexpr float scaleY = scaleX * elevationSin;
  static Vec project(Vec v) {
    return {(v.x - v.y) * scaleX, (v.x + v.y) * scaleY};
  }
  static Vec inverse(Vec v) {
    return {(v.x / scaleX + v.y / scaleY) * .5f,
            (v.y / scaleY - v.x / scaleX) * .5f};
  }
  Vec screen(Vec p) const { return center + project(p - focus); }
  Vec world(Vec p) const { return focus + inverse(p - center); }
};
