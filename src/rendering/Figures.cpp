#include "rendering/Figures.hpp"
#include "rendering/Architecture.hpp"
#include "rendering/Camera.hpp"
#include <algorithm>
#include <rlgl.h>

namespace {
void sprite(Texture2D atlas, Vec pos, Vec facing, int costume, float stride,
            bool moving, Color tint, bool recoil = false) {
  Vec direction = IsoCamera::project(facing);
  float angle = std::atan2(direction.y / IsoCamera::elevationSin, direction.x);
  int row = 8 * costume + (int(std::lround(angle * 4 / PI)) + 8) % 8;
  int frame = moving ? 1 + int(stride * 8) % 8 : 0;
  if (recoil)
    frame = 9;
  constexpr float unit = 56, cell = 128, foot = 113;
  Vec right{IsoCamera::diagonal, -IsoCamera::diagonal};
  Vec left = pos - right * (cell / (2 * unit)),
      end = pos + right * (cell / (2 * unit));
  auto vertex = [&](Vec p, float h, float x, float y) {
    rlTexCoord2f((frame + x) / 10.f, (row + y) / 24.f);
    rlVertex3f(p.x, h, p.y);
  };
  rlSetTexture(atlas.id);
  rlBegin(RL_QUADS);
  rlColor4ub(tint.r, tint.g, tint.b, tint.a);
  vertex(left, foot / unit, 0, 0);
  vertex(left, (foot - cell) / unit, 0, 1);
  vertex(end, (foot - cell) / unit, 1, 1);
  vertex(end, foot / unit, 1, 0);
  rlEnd();
  rlSetTexture(0);
}
} // namespace
void drawFigures(const Game &g, Texture2D atlas) {
  // Opaque solids have written depth. Sprite alpha must never write the
  // rectangular billboard into the depth buffer.
  rlDrawRenderBatchActive();
  rlDisableDepthMask();
  rlDisableDepthTest();
  auto player = [&](Color tint) {
    sprite(atlas, g.player.pos, g.player.facing, 0, g.player.stride,
           g.player.moving, tint, g.pistol.flash > .04f);
  };
  player(
      {255, 255, 255, 64}); // quiet silhouette when the roof hides the player
  rlDrawRenderBatchActive();
  rlEnableDepthTest();
  struct Actor {
    Vec pos;
    const Walker *walker;
  };
  std::vector<Actor> actors{{g.player.pos, nullptr}};
  for (auto &w : g.walkers)
    actors.push_back({w.pos, &w});
  std::sort(actors.begin(), actors.end(), [](auto a, auto b) {
    return a.pos.x + a.pos.y < b.pos.x + b.pos.y;
  });
  for (auto actor : actors) {
    if (auto w = actor.walker)
      sprite(atlas, w->pos, w->facing, 1 + w->outfit, w->stride, w->moving,
             WHITE);
    else
      player(g.player.protection > .6f ? Color{219, 159, 159, 255} : WHITE);
  }
  rlDrawRenderBatchActive();
  rlEnableDepthMask();
  if (g.pistol.flash > 0) {
    Vec dir = unit(g.pistol.end - g.pistol.start);
    float muzzle = std::min(.82f, length(g.pistol.end - g.pistol.start));
    auto start = elevated(g.pistol.start + dir * muzzle, 1.39f);
    DrawLine3D(start, elevated(g.pistol.end, 1.39f), {243, 239, 228, 180});
    DrawSphereEx(start, .085f, 4, 6, RAYWHITE);
  }
}
