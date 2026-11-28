#pragma once
#include "entities/Actors.hpp"
#include "world/District.hpp"
enum class Aim { Auto, Manual };
struct Pistol {
  static constexpr int capacity = 8, damage = 30;
  static constexpr float range = 13, interval = .36f, reloadTime = 1.5f;
  int rounds = capacity;
  float cooldown{}, reload{}, flash{};
  Vec start{}, end{};
  void tick(const District &map, Player &player, std::vector<Walker> &walkers,
            Aim mode, Vec cursor, bool fire, bool refill, float dt);
};
