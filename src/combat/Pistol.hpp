#pragma once
#include "entities/Actors.hpp"
#include "world/District.hpp"
#include <algorithm>
enum class Aim { Auto, Manual };
struct Pistol {
  int capacity = 8;
  static constexpr int damage = 30;
  static constexpr float range = 13, interval = .36f, reloadTime = 1.5f;
  int rounds = capacity;
  float cooldown{}, reload{}, flash{};
  float fireMultiplier = 1, reloadMultiplier = 1, damageMultiplier = 1,
        rangeMultiplier = 1;
  Vec start{}, end{};
  void tick(const District &map, Player &player, std::vector<Walker> &walkers,
            Aim mode, Vec cursor, bool fire, bool refill, float dt);
  float fireInterval() const {
    return std::max(.16f, interval * fireMultiplier);
  }
  float reloadDuration() const {
    return std::max(.45f, reloadTime * reloadMultiplier);
  }
  float rangeDistance() const { return range * rangeMultiplier; }
};
