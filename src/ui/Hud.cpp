#include "ui/Hud.hpp"
namespace {
constexpr Color panel{32, 32, 33, 251}, white{244, 242, 239, 255},
    pale{194, 192, 189, 255};
void lettering(Font font, const char *s, float x, float y, float size,
               float spacing = 1, Color color = white) {
  DrawTextEx(font, s, {x, y}, size, spacing, color);
}
void plate(float x, float y, float w, float h, float slant) {
  Vector2 a{x + slant, y}, b{x + w, y}, c{x + w - slant, y + h}, d{x, y + h};
  DrawTriangle(a, d, c, panel);
  DrawTriangle(a, c, b, panel);
}
void pistolIcon(int x, int y) {
  DrawRectangle(x + 3, y, 31, 5, white);
  DrawRectangle(x, y + 4, 29, 4, white);
  DrawRectanglePro({float(x + 3), float(y + 7), 7, 13}, {0, 0}, 15, white);
  DrawRectangleLines(x + 8, y + 7, 9, 5, white);
}
Rectangle upgradePanel() {
  float width = std::min(790, GetScreenWidth() - 24);
  return {(GetScreenWidth() - width) / 2, (GetScreenHeight() - 340) / 2.f,
          width, 340};
}
Rectangle upgradeRow(Rectangle box, int i) {
  return {box.x + 24, box.y + 88 + i * 72, box.width - 48, 60};
}
int hoveredUpgrade() {
  Rectangle box = upgradePanel();
  for (int i = 0; i < 3; ++i)
    if (CheckCollisionPointRec(GetMousePosition(), upgradeRow(box, i)))
      return i;
  return -1;
}
void drawUpgradeScreen(const Game &g, Font font) {
  DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0, 0, 0, 95});
  Rectangle box = upgradePanel();
  DrawRectangleRec(box, panel);
  lettering(font, "SURVIVAL MILESTONE", box.x + 24, box.y + 14, 14, 1.6f, pale);
  lettering(font, TextFormat("LEVEL %02d", g.level), box.x + 24, box.y + 36,
            32);
  lettering(font, "CHOOSE ONE UPGRADE", box.x + box.width - 184, box.y + 49,
            14);
  int hover = hoveredUpgrade();
  const auto &offer = g.upgradeSystem.offer();
  for (int i = 0; i < 3; ++i) {
    Rectangle row = upgradeRow(box, i);
    DrawRectangleRec(row, i == hover ? Color{75, 74, 73, 255}
                                     : Color{45, 45, 46, 255});
    DrawRectangle(row.x, row.y, 3, row.height, i == hover ? white : pale);
    lettering(font, TextFormat("%02d", i + 1), row.x + 15, row.y + 18, 19);
    const auto &upgrade =
        UpgradeSystem::catalogue()[static_cast<size_t>(offer[i])];
    lettering(font, upgrade.name, row.x + 62, row.y + 5, 21);
    lettering(font, upgrade.effect, row.x + 62, row.y + 33, 16, .4f, pale);
  }
  lettering(font, "PRESS 1, 2, 3  /  CLICK AN UPGRADE", box.x + 24, box.y + 304,
            14, 1, pale);
}
} // namespace
void drawHud(const Game &g, Font font, bool debug) {
  const int w = GetScreenWidth(), h = GetScreenHeight();
  plate(-12, 0, 184, 39, 12);
  DrawRectangle(15, 12, 3, 15,
                g.player.protection > 0 ? Color{155, 61, 67, 255} : pale);
  lettering(font, "BLACKOUT", 27, 6, 23, 2.2f);
  plate(w / 2.f - 95, 0, 190, 59, 14);
  const char *time = TextFormat("%02lld:%02lld", g.ticks / Game::ticksPerLevel,
                                g.ticks / 60 % 60);
  lettering(font, time, (w - MeasureTextEx(font, time, 31, 1).x) / 2, 2, 31);
  const char *level = TextFormat("LEVEL %02d", g.level);
  lettering(font, level, (w - MeasureTextEx(font, level, 14, 1).x) / 2, 34, 14);
  DrawRectangle(w / 2 - 65, 51, 130, 3, {95, 94, 94, 255});
  DrawRectangle(w / 2 - 65, 51, int(130 * g.levelProgress()), 3, white);
  plate(-14, h - 52, 220, 52, -15);
  lettering(font, "HP", 17, h - 47, 17, 1.4f);
  lettering(font, TextFormat("%d / %d", g.player.hp, g.player.maxHp), 111,
            h - 48, 18);
  DrawRectangle(17, h - 21, 163, 7, {95, 94, 94, 255});
  DrawRectangle(17, h - 21, 163 * g.player.hp / g.player.maxHp, 7,
                g.player.hp <= 24 ? Color{161, 67, 73, 255} : white);
  plate(w - 259, h - 52, 280, 52, 15);
  pistolIcon(w - 225, h - 35);
  lettering(font, TextFormat("%02d / %02d", g.pistol.rounds, g.pistol.capacity),
            w - 176, h - 40, 24, .5f);
  DrawRectangle(w - 96, h - 38, 1, 23, {114, 113, 114, 255});
  lettering(font, g.aim == Aim::Auto ? "AUTO" : "MANUAL", w - 83, h - 37, 19);
  if (g.pistol.reload > 0) {
    DrawRectangle(w - 176, h - 12, 64, 3, GRAY);
    DrawRectangle(w - 176, h - 12,
                  int(64 * (1 - g.pistol.reload / g.pistol.reloadDuration())),
                  3, white);
  }
  if (debug) {
    DrawRectangle(12, 48, 277, 24, panel);
    lettering(font,
              TextFormat("%d FPS     XY %.1f, %.1f     ENT %d", GetFPS(),
                         g.player.pos.x, g.player.pos.y,
                         int(g.walkers.size() + 1)),
              20, 50, 15, .5f);
  }
  if (g.state == State::LevelUp)
    drawUpgradeScreen(g, font);
  if (g.state != State::Playing && g.state != State::LevelUp) {
    int x = w / 2 - 163, y = h / 2 - 78;
    DrawRectangle(x, y, 326, 156, panel);
    lettering(font, g.state == State::Paused ? "PAUSED" : "RUN OVER", x + 19,
              y + 9, 32);
    lettering(font,
              TextFormat("Time %02lld:%02lld     Kills %d",
                         g.ticks / Game::ticksPerLevel, g.ticks / 60 % 60,
                         g.kills),
              x + 20, y + 55, 20);
    lettering(font,
              g.state == State::Paused
                  ? "WASD Move   T Aim   LMB Fire   R Reload"
                  : "ENTER Restart",
              x + 20, y + 93, 15, .4f, pale);
    lettering(font,
              g.state == State::Paused ? "ESC Resume     F3 Debug     Q Quit"
                                       : "Q Quit",
              x + 20, y + 119, 16, .5f);
  }
}

int readUpgradeChoice() {
  for (int i = 0; i < 3; ++i)
    if (IsKeyPressed(KEY_ONE + i))
      return i;
  return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ? hoveredUpgrade() : -1;
}
