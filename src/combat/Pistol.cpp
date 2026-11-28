#include "combat/Pistol.hpp"
#include <algorithm>
void Pistol::tick(const District &map, Player &p, std::vector<Walker> &walkers,
                  Aim mode, Vec cursor, bool fire, bool refill, float dt) {
  cooldown = std::max(0.f, cooldown - dt);
  flash = std::max(0.f, flash - dt);
  if (reload > 0) {
    reload = std::max(0.f, reload - dt);
    if (reload == 0)
      rounds = capacity;
  }
  if (refill && rounds < capacity && reload == 0)
    reload = reloadTime;
  Vec direction = cursor - p.pos;
  if (mode == Aim::Auto) {
    fire = false;
    float closest = range;
    for (auto &w : walkers) {
      float d = length(w.pos - p.pos);
      if (w.hp > 0 && d <= closest && map.trace(p.pos, w.pos) >= 1) {
        direction = w.pos - p.pos;
        closest = d;
        fire = true;
      }
    }
    if (!fire)
      return;
  }
  if (length(direction) > .0001f)
    p.facing = unit(direction);
  if (!fire || cooldown > 0 || reload > 0)
    return;
  start = p.pos;
  float limit = range * map.trace(start, start + p.facing * range);
  Walker *hit = nullptr;
  for (auto &w : walkers) {
    Vec diff = w.pos - start;
    float along = dot(diff, p.facing);
    float side2 = dot(diff, diff) - along * along;
    constexpr float radius = .34f;
    if (w.hp <= 0 || side2 > radius * radius)
      continue;
    float offset = std::sqrt(radius * radius - side2);
    if (along + offset < 0)
      continue;
    float entry = std::max(0.f, along - offset);
    if (entry < limit) {
      limit = entry;
      hit = &w;
    }
  }
  end = start + p.facing * limit;
  if (hit)
    hit->hp -= damage;
  flash = .09f;
  cooldown = interval;
  if (--rounds == 0)
    reload = reloadTime;
}
