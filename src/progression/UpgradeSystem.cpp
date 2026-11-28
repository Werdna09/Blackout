#include "progression/UpgradeSystem.hpp"
#include <algorithm>

const std::array<Upgrade, UpgradeSystem::size> &UpgradeSystem::catalogue() {
  static constexpr std::array<Upgrade, size> upgrades{
      {{UpgradeId::Vitality, "Vitality", "Gain 15 max HP and heal 15 HP", 5},
       {UpgradeId::FirstAid, "First aid", "Recover up to 30 HP now", 0},
       {UpgradeId::Conditioning, "Conditioning", "Movement speed +8%", 5},
       {UpgradeId::StoppingPower, "Stopping power",
        "Pistol damage +15% (up to double damage)", 5},
       {UpgradeId::QuickDraw, "Quick draw", "Time between shots -8%", 6},
       {UpgradeId::FastHands, "Fast hands", "Reload time -10%", 5},
       {UpgradeId::ExtendedMag, "Extended magazine",
        "Magazine capacity +2 rounds", 4},
       {UpgradeId::Marksman, "Marksman", "Pistol range +12%", 5},
       {UpgradeId::ThickSkin, "Thick skin",
        "Reduce incoming damage by another 10 percentage points", 5},
       {UpgradeId::Adrenaline, "Adrenaline",
        "Post-hit protection lasts 0.15 s longer", 5},
       {UpgradeId::FieldReload, "Field reload",
        "Immediately refill and ready the pistol", 0},
       {UpgradeId::Brace, "Brace",
        "Activate one full period of hit protection now", 0}}};
  return upgrades;
}

void UpgradeSystem::present() {
  if (pending_)
    return;
  std::vector<UpgradeId> available;
  for (const auto &u : catalogue()) {
    if (u.id == UpgradeId::FieldReload || u.id == UpgradeId::Brace)
      continue;
    if (u.maxStacks == 0 || count(u.id) < u.maxStacks)
      available.push_back(u.id);
  }
  // First aid stays eligible. These immediate effects keep three distinct
  // choices available even after the last permanent upgrade reaches its cap.
  if (available.size() < offer_.size()) {
    available.push_back(UpgradeId::FieldReload);
    available.push_back(UpgradeId::Brace);
  }
  std::shuffle(available.begin(), available.end(), random_);
  std::copy_n(available.begin(), offer_.size(), offer_.begin());
  pending_ = true;
}

bool UpgradeSystem::choose(int index, Player &p, Pistol &gun) {
  if (!pending_ || index < 0 || index >= static_cast<int>(offer_.size()))
    return false;
  UpgradeId id = offer_[index];
  switch (id) {
  case UpgradeId::Vitality:
    p.maxHp += 15;
    p.hp = std::min(p.maxHp, p.hp + 15);
    break;
  case UpgradeId::FirstAid:
    p.hp = std::min(p.maxHp, p.hp + 30);
    break;
  case UpgradeId::Conditioning:
    p.speed = std::min(7.f, p.speed * 1.08f);
    break;
  case UpgradeId::StoppingPower:
    gun.damageMultiplier = std::min(2.f, gun.damageMultiplier * 1.15f);
    break;
  case UpgradeId::QuickDraw: {
    float previous = gun.fireInterval();
    gun.fireMultiplier *= .92f;
    gun.cooldown *= gun.fireInterval() / previous;
    break;
  }
  case UpgradeId::FastHands: {
    float previous = gun.reloadDuration();
    gun.reloadMultiplier *= .9f;
    gun.reload *= gun.reloadDuration() / previous;
    break;
  }
  case UpgradeId::ExtendedMag:
    gun.capacity += 2;
    gun.rounds += 2;
    break;
  case UpgradeId::Marksman:
    gun.rangeMultiplier = std::min(1.8f, gun.rangeMultiplier * 1.12f);
    break;
  case UpgradeId::ThickSkin:
    p.damageReduction = std::min(.8f, p.damageReduction + .1f);
    break;
  case UpgradeId::Adrenaline:
    p.protectionDuration = std::min(1.55f, p.protectionDuration + .15f);
    break;
  case UpgradeId::FieldReload:
    gun.rounds = gun.capacity;
    gun.reload = gun.cooldown = 0;
    break;
  case UpgradeId::Brace:
    p.protection = p.protectionDuration;
    break;
  case UpgradeId::Count:
    return false;
  }
  auto slot = static_cast<size_t>(id);
  if (catalogue()[slot].maxStacks > 0)
    ++stacks_[slot];
  pending_ = false;
  return true;
}

void UpgradeSystem::reset() {
  offer_ = {};
  stacks_ = {};
  pending_ = false;
}
