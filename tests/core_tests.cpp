#include "core/Game.hpp"
#include "rendering/Camera.hpp"
#include <cstdlib>
#include <iostream>
#include <string_view>

static void require(bool ok, const char *message) {
  if (!ok) {
    std::cerr << message << '\n';
    std::exit(1);
  }
}
static void projection() {
  for (IsoCamera c :
       {IsoCamera{{0, 0}, {560, 360}}, IsoCamera{{-10, 4}, {340, 180}}}) {
    for (Vec p : {Vec{3, -1}, Vec{-14, 18}, Vec{.23f, -.18f}})
      require(length(c.world(c.screen(p)) - p) < .0001f, "mouse round trip");
    require(length(c.screen(c.focus + Vec{1, 0}) - c.center -
                   Vec{16.97056f, 10.18234f}) < .001f,
            "axis orientation");
  }
}
static void movement() {
  Game a, b;
  for (int i = 0; i < 30; ++i) {
    a.tick({{1, 0}});
    b.tick({{1, -1}});
  }
  require(std::abs(length(a.player.pos) - length(b.player.pos)) < .001f,
          "diagonal speed");
  require(std::abs(length(a.player.pos) - a.player.speed * .5f) < .001f,
          "ground speed");
  require(std::abs(IsoCamera::project(a.player.pos).y) < .001f,
          "D moves right");
  auto &block = a.map.blocks[0];
  a.player.pos = block.world({0, -block.half.y - 1});
  Vec towards = block.side();
  Input input{{towards.x - towards.y, towards.x + towards.y}};
  for (int i = 0; i < 120; ++i) {
    a.tick(input);
    require(a.map.free(a.player.pos), "entered building");
  }
  require(block.local(a.player.pos).y < -block.half.y, "crossed facade");
}
static void districtGeometry() {
  District map;
  for (size_t i = 0; i < map.blocks.size(); ++i) {
    auto &a = map.blocks[i];
    require(!map.free(a.center), "solid footprint missing from collisions");
    for (size_t j = 0; j < i; ++j) {
      auto &b = map.blocks[j];
      // Separating-axis test for two oriented rectangles.
      bool separated = false;
      for (Vec n : {a.axis, a.side(), b.axis, b.side()}) {
        auto radius = [n](const Block &object) {
          return std::abs(dot(n, object.axis)) * object.half.x +
                 std::abs(dot(n, object.side())) * object.half.y;
        };
        separated |=
            std::abs(dot(a.center - b.center, n)) >= radius(a) + radius(b);
      }
      require(separated, "two city objects occupy the same footprint");
    }
  }
}
static void navigation() {
  Game g;
  const Block &stall = g.map.blocks[12];
  Vec start = stall.center - Vec{3, 0}, goal = stall.center + Vec{3, 0};
  require(g.map.trace(start, goal) < 1, "test must cross building");
  Walker w{start};
  w.lastSeen = goal;
  w.chasing = true;
  g.walkers = {w};
  g.player.pos = goal;
  g.toggleAim();
  for (int i = 0; i < 700 && g.player.hp == 100; ++i) {
    g.tick({});
    require(g.map.free(g.walkers.front().pos), "walker entered wall");
  }
  require(length(g.walkers.front().pos - goal) < .84f && g.player.hp < 100,
          "walker failed to navigate and attack");
  g.restart();
  g.toggleAim();
  for (int i = 0; i < 650; ++i) {
    auto count = g.walkers.size();
    g.tick({});
    if (g.walkers.size() > count) {
      Vec p = g.walkers.back().pos;
      require(g.map.free(p) && length(p - g.player.pos) >= 8, "invalid spawn");
    }
  }
  require(g.walkers.size() > 2, "spawn timer");
}
static void combat() {
  Game g;
  g.walkers = {Walker{{4, 0}}, Walker{{2, 0}}};
  g.tick({});
  require(g.walkers[1].hp == 30 && g.walkers[0].hp == 60,
          "nearest auto target");
  float cooldown = g.pistol.cooldown;
  g.toggleAim();
  require(g.aim == Aim::Manual && cooldown == g.pistol.cooldown,
          "toggle reset");
  Input fire{{}, {2, 0}, true};
  g.tick(fire);
  require(g.pistol.rounds == 7, "extra shot on toggle");
  for (int i = 0; i < 24; ++i)
    g.tick(fire);
  require(g.kills == 1 && g.pistol.rounds == 6, "manual hit and death");
  g.tick({{}, {}, false, true});
  g.toggleAim();
  require(g.pistol.reload > 1 && g.pistol.rounds == 6, "shared reload");
  g.walkers.clear();
  for (int i = 0; i < 95; ++i)
    g.tick({});
  require(g.pistol.rounds == 8, "reload completion");
  g.player.pos = {3, 8};
  g.walkers = {Walker{{9, 8}}};
  g.tick({});
  require(g.pistol.rounds == 8, "auto acquired through stall");
  g.toggleAim();
  g.tick({{}, {9, 8}, true});
  require(g.pistol.rounds == 7 && g.walkers.front().hp == 60 &&
              g.pistol.end.x < 6,
          "manual wall impact");
  g.restart();
  g.walkers = {Walker{{16, 0}}};
  g.tick({});
  require(g.pistol.rounds == 8, "auto range");
  g.toggleAim();
  for (int i = 0; i < 8; ++i) {
    g.tick({{}, {0, -4}, true});
    if (i < 7)
      for (int t = 0; t < 23; ++t)
        g.tick({});
  }
  require(g.pistol.rounds == 0 && g.pistol.reload > 0,
          "empty magazine starts reload");
  float remaining = g.pistol.reload;
  g.toggleAim();
  require(g.pistol.reload == remaining, "toggle during reload");
}
static void lifecycle() {
  Game g;
  g.toggleAim();
  g.walkers = {Walker{{.5f, 0}}};
  g.tick({});
  int hp = g.player.hp;
  g.pause();
  g.tick({{1, 0}});
  require(g.player.hp == hp && g.ticks == 1 && length(g.player.pos) == 0,
          "pause freeze");
  g.pause();
  for (int i = 0; i < 600 && g.state == State::Playing; ++i)
    g.tick({});
  require(g.state == State::GameOver && g.player.hp == 0, "player death");
  auto ticks = g.ticks;
  g.tick({});
  require(ticks == g.ticks, "game over freeze");
  g.restart();
  require(g.player.hp == 100 && g.ticks == 0 && g.state == State::Playing &&
              g.aim == Aim::Auto && g.walkers.size() == 2 && g.kills == 0,
          "fresh run");
}
static void fixedClock() {
  Game a, b;
  StepClock fast, slow;
  for (int i = 0; i < 120; ++i)
    for (int j = fast.advance(1. / 120); j > 0; --j)
      a.tick({{0, -1}});
  for (int i = 0; i < 30; ++i)
    for (int j = slow.advance(1. / 30); j > 0; --j)
      b.tick({{0, -1}});
  require(a.ticks == 60 && b.ticks == 60 &&
              length(a.player.pos - b.player.pos) < .0001f,
          "frame independence");
  require(fast.advance(10) == 8, "catch-up limit");
}
static bool near(float a, float b) { return std::abs(a - b) < .0001f; }

static void progression() {
  Game g;
  require(g.level == 1 && g.ticks == 0 && g.levelProgress() == 0 &&
              !g.chooseUpgrade(0),
          "new run progression");
  // Let AUTO fight normally. Kills must neither advance the level nor the bar.
  for (int i = 0; i < Game::ticksPerLevel - 2; ++i)
    g.tick({});
  require(g.kills > 0 && g.level == 1 && g.ticks == 3598 &&
              near(g.levelProgress(), 3598.f / 3600),
          "early level or kill XP");
  g.pause();
  g.tick({});
  require(g.ticks == 3598, "pause advanced progression");
  g.pause();
  g.pistol.reload = 1;
  g.player.protection = .5f;
  g.walkers = {Walker{{2, 0}}};
  StepClock clock;
  for (int steps = clock.advance(1); steps > 0; --steps)
    g.tick({});
  require(g.level == 2 && g.ticks == 3600 && g.state == State::LevelUp &&
              g.upgradeSystem.pending(),
          "catch-up crossed the milestone");
  const auto offer = g.upgradeSystem.offer();
  auto player = g.player;
  auto pistol = g.pistol;
  auto walkers = g.walkers;
  g.pause();
  g.toggleAim();
  require(!g.chooseUpgrade(-1) && !g.chooseUpgrade(3),
          "invalid selection accepted");
  for (int i = 0; i < 180; ++i)
    g.tick({{1, 0}, {3, 0}, true, true});
  require(g.ticks == 3600 && g.level == 2 && g.aim == Aim::Auto &&
              g.upgradeSystem.offer() == offer && g.player.hp == player.hp &&
              g.player.protection == player.protection &&
              length(g.player.pos - player.pos) == 0 &&
              g.pistol.reload == pistol.reload &&
              g.pistol.rounds == pistol.rounds &&
              g.pistol.cooldown == pistol.cooldown &&
              g.walkers.size() == walkers.size() &&
              length(g.walkers.front().pos - walkers.front().pos) == 0,
          "level-up did not freeze world");
  require(g.chooseUpgrade(2) && !g.chooseUpgrade(2) &&
              g.state == State::Playing && !g.upgradeSystem.pending(),
          "choice must resume exactly once");
  for (int i = 0; i < Game::ticksPerLevel; ++i)
    g.tick({});
  require(g.level == 3 && g.ticks == 7200 && g.state == State::LevelUp,
          "second milestone");
  g.restart();
  g.ticks = Game::ticksPerLevel - 1;
  g.player.hp = 1;
  g.walkers = {Walker{g.player.pos}};
  g.tick({});
  require(g.state == State::GameOver && g.level == 1 &&
              !g.upgradeSystem.pending(),
          "death on milestone offered upgrade");
  g.tick({});
  require(g.ticks == Game::ticksPerLevel, "death advanced clock");
}

static void upgrades() {
  Game g;
  g.upgradeSystem = UpgradeSystem(42);
  const auto &catalogue = UpgradeSystem::catalogue();
  std::array<bool, static_cast<size_t>(UpgradeId::Count)> chosen{};
  // Prefer permanent choices to exhaust the pool; exercise every instant
  // effect as well once the last stack has been taken.
  for (int minute = 1; minute <= 100; ++minute) {
    g.ticks = static_cast<long long>(minute) * Game::ticksPerLevel - 1;
    g.tick({});
    require(g.state == State::LevelUp && g.level == minute + 1,
            "late run lost a level");
    auto offer = g.upgradeSystem.offer();
    require(offer[0] != offer[1] && offer[1] != offer[2] &&
                offer[0] != offer[2],
            "duplicate choice");
    int choice = -1;
    for (int i = 0; i < 3; ++i) {
      auto id = offer[i];
      auto &u = catalogue[static_cast<size_t>(id)];
      require(u.id == id, "catalogue entry mismatch");
      if (u.maxStacks) {
        require(g.upgradeSystem.count(id) < u.maxStacks,
                "capped upgrade offered");
        choice = i;
      }
    }
    if (choice < 0)
      choice = minute % 3;
    auto id = offer[choice];
    int stacks = g.upgradeSystem.count(id);
    auto slot = static_cast<size_t>(id);
    g.player.hp =
        (id == UpgradeId::FirstAid && chosen[slot]) ? g.player.maxHp - 1 : 40;
    chosen[slot] = true;
    g.player.protection = 0;
    g.pistol.rounds = 1;
    g.pistol.reload = g.pistol.reloadDuration() / 2;
    g.pistol.cooldown = g.pistol.fireInterval() / 2;
    auto player = g.player;
    auto gun = g.pistol;
    require(g.chooseUpgrade(choice), "valid choice rejected");
    switch (id) {
    case UpgradeId::Vitality:
      require(g.player.hp == 55 && g.player.maxHp == player.maxHp + 15,
              "vitality");
      break;
    case UpgradeId::FirstAid:
      require(g.player.hp == std::min(player.maxHp, player.hp + 30),
              "first aid");
      break;
    case UpgradeId::Conditioning:
      require(g.player.speed > player.speed && g.player.speed <= 7,
              "conditioning");
      break;
    case UpgradeId::StoppingPower:
      require(g.pistol.damageMultiplier > gun.damageMultiplier &&
                  g.pistol.damageMultiplier <= 2,
              "damage");
      break;
    case UpgradeId::QuickDraw:
      require(g.pistol.fireInterval() < gun.fireInterval() &&
                  g.pistol.fireInterval() >= .16f &&
                  near(g.pistol.cooldown, g.pistol.fireInterval() / 2),
              "fire interval");
      break;
    case UpgradeId::FastHands:
      require(g.pistol.reloadDuration() < gun.reloadDuration() &&
                  g.pistol.reloadDuration() >= .45f &&
                  near(g.pistol.reload, g.pistol.reloadDuration() / 2),
              "reload duration");
      break;
    case UpgradeId::ExtendedMag:
      require(g.pistol.capacity == gun.capacity + 2 && g.pistol.rounds == 3,
              "magazine");
      break;
    case UpgradeId::Marksman:
      require(g.pistol.rangeDistance() > gun.rangeDistance() &&
                  g.pistol.rangeDistance() <= Pistol::range * 1.8f,
              "range");
      break;
    case UpgradeId::ThickSkin:
      require(near(g.player.damageReduction, player.damageReduction + .1f),
              "damage reduction");
      break;
    case UpgradeId::Adrenaline:
      require(
          near(g.player.protectionDuration, player.protectionDuration + .15f),
          "hit protection duration");
      break;
    case UpgradeId::Brace:
      require(g.player.protection == g.player.protectionDuration,
              "immediate protection");
      break;
    case UpgradeId::FieldReload:
      require(g.pistol.rounds == g.pistol.capacity && g.pistol.reload == 0 &&
                  g.pistol.cooldown == 0,
              "immediate reload");
      break;
    case UpgradeId::Count:
      require(false, "unknown choice");
    }
    if (catalogue[static_cast<size_t>(id)].maxStacks)
      require(g.upgradeSystem.count(id) == stacks + 1, "stack not recorded");
  }
  require(
      std::all_of(chosen.begin(), chosen.end(), [](bool used) { return used; }),
      "some upgrade effects were never exercised");
  for (auto &u : catalogue)
    require(g.upgradeSystem.count(u.id) == u.maxStacks,
            "failed to exhaust upgrades");
  g.walkers = {Walker{g.player.pos}};
  g.player.hp = g.player.maxHp;
  g.player.protection = 0;
  g.toggleAim();
  g.tick({});
  require(g.player.hp == 169 && near(g.player.protection, 1.55f),
          "modified contact hit");

  g.ticks = 101LL * Game::ticksPerLevel - 1;
  g.tick({});
  require(g.upgradeSystem.pending(), "expected outstanding offer");
  g.restart();
  for (auto &u : catalogue)
    require(g.upgradeSystem.count(u.id) == 0, "restart retained stacks");
  Player fresh;
  require(!g.chooseUpgrade(0) && !g.upgradeSystem.pending() && g.level == 1 &&
              g.levelProgress() == 0 && g.ticks == 0 && g.kills == 0 &&
              g.player.maxHp == fresh.maxHp && g.player.hp == fresh.hp &&
              g.player.speed == fresh.speed && g.player.damageReduction == 0 &&
              g.player.protectionDuration == fresh.protectionDuration &&
              g.player.protection == 0 && g.pistol.rounds == 8 &&
              g.pistol.capacity == 8 &&
              g.pistol.rangeDistance() == Pistol::range &&
              g.pistol.damageMultiplier == 1 &&
              g.pistol.reloadDuration() == Pistol::reloadTime &&
              g.pistol.fireInterval() == Pistol::interval &&
              g.pistol.cooldown == 0 && g.pistol.reload == 0,
          "restart retained upgrade effects");
}

static void upgradedCombat() {
  District map;
  map.blocks.clear();
  for (Aim mode : {Aim::Auto, Aim::Manual}) {
    Player player;
    Pistol gun;
    gun.damageMultiplier = 1.15f;
    gun.rangeMultiplier = 1.12f;
    gun.reloadMultiplier = .9f;
    gun.fireMultiplier = .92f;
    gun.rounds = 1;
    std::vector<Walker> targets{Walker{{14, 0}}};
    gun.tick(map, player, targets, mode, {14, 0}, true, false, .01f);
    require(targets[0].hp == 25 && near(gun.end.x, 13.66f) &&
                gun.cooldown == gun.fireInterval() &&
                gun.reload == gun.reloadDuration(),
            "upgraded shot past base range");
    targets = {Walker{{16, 0}}};
    gun.tick(map, player, targets, mode, {16, 0}, true, false, 2);
    require(targets[0].hp == 60 &&
                (mode == Aim::Auto ? gun.rounds == gun.capacity
                                   : near(gun.end.x, gun.rangeDistance())),
            "upgraded range limit");
  }
  for (float wall : {8.f, 14.f}) {
    map.blocks = {Block{{wall, 0}, {.1f, 2}, {1, 0}, 2}};
    for (Aim mode : {Aim::Auto, Aim::Manual}) {
      Player player;
      Pistol gun;
      gun.rangeMultiplier = 1.5f;
      std::vector<Walker> targets{Walker{{wall + 1, 0}}};
      gun.tick(map, player, targets, mode, targets.front().pos, true, false,
               .01f);
      require(targets.front().hp == 60 &&
                  (mode == Aim::Auto ? gun.rounds == gun.capacity
                                     : near(gun.end.x, wall - .1f)),
              "wall did not clip upgraded ray");
    }
  }
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  std::string_view name = argv[1];
  if (name == "district")
    districtGeometry();
  else if (name == "projection")
    projection();
  else if (name == "movement")
    movement();
  else if (name == "navigation")
    navigation();
  else if (name == "combat")
    combat();
  else if (name == "lifecycle")
    lifecycle();
  else if (name == "progression")
    progression();
  else if (name == "upgrades")
    upgrades();
  else if (name == "upgraded_combat")
    upgradedCombat();
  else if (name == "clock")
    fixedClock();
  else
    return 2;
}
