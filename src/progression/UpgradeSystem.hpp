#pragma once
#include "combat/Pistol.hpp"
#include <array>
#include <random>

enum class UpgradeId {
  Vitality,
  FirstAid,
  Conditioning,
  StoppingPower,
  QuickDraw,
  FastHands,
  ExtendedMag,
  Marksman,
  ThickSkin,
  Adrenaline,
  FieldReload,
  Brace,
  Count
};
struct Upgrade {
  UpgradeId id;
  const char *name;
  const char *effect;
  int maxStacks; // Zero for repeatable, immediate effects.
};
class UpgradeSystem {
  static constexpr size_t size = static_cast<size_t>(UpgradeId::Count);
  std::array<int, size> stacks_{};
  std::array<UpgradeId, 3> offer_{};
  std::mt19937 random_;
  bool pending_{};

public:
  explicit UpgradeSystem(
      std::mt19937::result_type seed = std::random_device{}())
      : random_(seed) {}
  static const std::array<Upgrade, size> &catalogue();
  const auto &offer() const { return offer_; }
  bool pending() const { return pending_; }
  int count(UpgradeId id) const { return stacks_[static_cast<size_t>(id)]; }
  void present();
  bool choose(int index, Player &player, Pistol &pistol);
  void reset();
};
