#pragma once
#include "core/Game.hpp"
#include "rendering/Camera.hpp"
#include <raylib.h>
class DistrictView {
  struct Island {
    std::vector<Vec> outer, inner;
  };
  std::vector<Island> islands;
  std::vector<std::vector<Vec>> shadows;

public:
  explicit DistrictView(const District &map);
  void draw(const Game &game, const IsoCamera &camera, Texture2D figures) const;
};
