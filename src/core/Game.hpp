#pragma once
#include "ai/Navigation.hpp"
#include "combat/Pistol.hpp"
#include "progression/UpgradeSystem.hpp"
#include <algorithm>
enum class State { Playing, Paused, LevelUp, GameOver };
struct Input {
  Vec axes{}, cursor{};
  bool fire{}, refill{};
};
struct StepClock {
  static constexpr double step = 1.0 / 60;
  double remainder{};
  int advance(double elapsed) {
    remainder += std::clamp(elapsed, 0.0, 8 * step);
    int steps = static_cast<int>(remainder / step);
    remainder -= steps * step;
    return steps;
  }
};
class Game {
public:
  const District map;

private:
  Navigation navigation;
  float spawnTimer{};
  unsigned spawnIndex{};
  void updateWalker(Walker &w, float dt);
  void spawn();

public:
  // Navigation is built from the same static geometry used for collisions.
  Game();
  State state = State::Playing;
  Aim aim = Aim::Auto;
  Player player;
  std::vector<Walker> walkers;
  Pistol pistol;
  static constexpr int ticksPerLevel = 3600;
  long long ticks{};
  int kills{}, level = 1;
  UpgradeSystem upgradeSystem;
  double survivalSeconds() const { return ticks * StepClock::step; }
  float levelProgress() const {
    return static_cast<float>(ticks % ticksPerLevel) / ticksPerLevel;
  }
  bool chooseUpgrade(int index);
  void toggleAim();
  void pause();
  void restart();
  void tick(Input input);
};
