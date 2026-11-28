#pragma once
#include "core/Vec.hpp"
#include <vector>
struct Player {
  Vec pos{}, facing{1, 0};
  int hp = 100, maxHp = 100;
  float damageReduction{}, protectionDuration = .8f;
  float speed = 4.6f, protection{};
  float stride{};
  bool moving{};
};
struct Walker {
  Vec pos, facing{0, 1};
  int hp = 60;
  float speed = 1.65f;
  Vec lastSeen{};
  bool chasing = false;
  float rethink{};
  std::vector<Vec> route{};
  float stride{};
  bool moving{};
  int outfit{};
};
