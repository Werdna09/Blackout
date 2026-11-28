#pragma once
#include "combat/Pistol.hpp"
#include <array>
#include <random>
#include <vector>
enum class UpgradeId{Vitality,FirstAid,Conditioning,StoppingPower,QuickDraw,FastHands,ExtendedMag,Marksman,ThickSkin,Adrenaline};
struct Upgrade{
 UpgradeId id;const char* name;const char* effect;int maxStacks;
};
struct Upgrades{
 int vitality{},conditioning{},stoppingPower{},quickDraw{},fastHands{},extendedMag{},marksman{},thickSkin{},adrenaline{};
 float reloadMultiplier=1,fireMultiplier=1,damageMultiplier=1,rangeMultiplier=1;
};
class UpgradeSystem{
 std::array<UpgradeId,3> offer_{};
 std::mt19937 random_{0xB1AC0};
 bool pending_{};
public:
 static const std::array<Upgrade,10>& catalogue();
 std::array<UpgradeId,3> offer()const{return offer_;}
 bool pending()const{return pending_;}
 bool present(Upgrades& stats,Player& player,Pistol& pistol);
 bool choose(int index,Upgrades& stats,Player& player,Pistol& pistol);
 void reset();
 int count(UpgradeId id)const;
};
