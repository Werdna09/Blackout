#include "core/Game.hpp"
Game::Game() : navigation(map) { restart(); }
void Game::restart() {
  player = {};
  upgradeSystem.reset();
  level = 1;
  pistol = {};
  ticks = 0;
  kills = 0;
  spawnIndex = 0;
  spawnTimer = 2;
  aim = Aim::Auto;
  state = State::Playing;
  walkers.clear();
  spawn();
  spawn();
}
void Game::spawn() {
  static constexpr Vec entries[] = {{-14, -1}, {4, -15},  {18, 4},  {1, 22},
                                    {-24, -1}, {17, -13}, {-6, 23}, {2, -17}};
  for (unsigned i = 0; i < std::size(entries); ++i) {
    Vec p = entries[spawnIndex++ % std::size(entries)];
    if (!map.free(p) || length(p - player.pos) < 8)
      continue;
    if (std::any_of(walkers.begin(), walkers.end(),
                    [p](auto &w) { return length(w.pos - p) < 1; }))
      continue;
    walkers.push_back(Walker{p});
    walkers.back().outfit = spawnIndex % 2;
    return;
  }
}
void Game::toggleAim() {
  if (state == State::Playing)
    aim = aim == Aim::Auto ? Aim::Manual : Aim::Auto;
}
void Game::pause() {
  if (state == State::Playing)
    state = State::Paused;
  else if (state == State::Paused)
    state = State::Playing;
}
void Game::updateWalker(Walker &w, float dt) {
  w.moving = false;
  float distance = length(player.pos - w.pos);
  bool sees = distance < 24 && map.trace(w.pos, player.pos) >= 1;
  if (sees) {
    w.lastSeen = player.pos;
    w.chasing = true;
  }
  if (!w.chasing)
    return;
  if (sees && distance < .83f) {
    if (player.protection <= 0) {
      player.hp = std::max(
          0, player.hp - int(std::lround(12 * (1 - player.damageReduction))));
      player.protection = player.protectionDuration;
    }
    return;
  }
  Vec goal = w.lastSeen;
  if (map.trace(w.pos, goal, bodyRadius) < 1) {
    w.rethink -= dt;
    if (w.rethink <= 0) {
      w.route = navigation.path(map, w.pos, goal);
      w.rethink = .45f;
    }
    if (w.route.empty())
      return;
    goal = w.route.front();
  } else {
    w.route.clear();
    w.rethink = 0;
  }
  Vec delta = goal - w.pos;
  if (length(delta) > 0)
    w.facing = unit(delta);
  Vec previous = w.pos;
  w.pos = map.move(w.pos, w.facing * std::min(length(delta), w.speed * dt));
  float travel = length(w.pos - previous);
  w.moving = travel > .0001f;
  w.stride = std::fmod(w.stride + travel / 1.23f, 1.f);
  if (length(w.pos - goal) < .002f) {
    if (!w.route.empty())
      w.route.erase(w.route.begin());
    else if (!sees)
      w.chasing = false;
  }
}
void Game::tick(Input input) {
  if (state != State::Playing)
    return;
  constexpr float dt = static_cast<float>(StepClock::step);
  ++ticks;
  player.protection = std::max(0.f, player.protection - dt);
  // Rotate screen-relative controls onto the two ground axes.
  Vec movement =
      unit({input.axes.x + input.axes.y, input.axes.y - input.axes.x});
  Vec previous = player.pos;
  player.pos = map.move(player.pos, movement * (player.speed * dt));
  float travel = length(player.pos - previous);
  player.moving = travel > .0001f;
  player.stride = std::fmod(player.stride + travel / 1.75f, 1.f);
  if (aim == Aim::Auto && length(movement) > 0)
    player.facing = movement;
  pistol.tick(map, player, walkers, aim, input.cursor, input.fire, input.refill,
              dt);
  kills += static_cast<int>(
      std::erase_if(walkers, [](auto &w) { return w.hp <= 0; }));
  for (auto &w : walkers)
    updateWalker(w, dt);
  if (player.hp == 0) {
    state = State::GameOver;
    return;
  }
  spawnTimer -= dt;
  if (spawnTimer <= 0) {
    if (walkers.size() < 32)
      spawn();
    spawnTimer = 2.6f;
  }
  if (ticks % ticksPerLevel == 0) {
    ++level;
    upgradeSystem.present();
    state = State::LevelUp;
  }
}

bool Game::chooseUpgrade(int index) {
  if (state != State::LevelUp)
    return false;
  if (!upgradeSystem.choose(index, player, pistol))
    return false;
  state = State::Playing;
  return true;
}
