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
  int ticks = g.ticks;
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
  else if (name == "clock")
    fixedClock();
  else
    return 2;
}
