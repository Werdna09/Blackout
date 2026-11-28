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
} // namespace
void drawHud(const Game &g, Font font, bool debug) {
  const int w = GetScreenWidth(), h = GetScreenHeight();
  plate(-12, 0, 184, 39, 12);
  DrawRectangle(15, 12, 3, 15,
                g.player.protection > 0 ? Color{155, 61, 67, 255} : pale);
  lettering(font, "BLACKOUT", 27, 6, 23, 2.2f);
  plate(w / 2.f - 65, 0, 130, 44, 14);
  const char *time = TextFormat("%02d:%02d", g.ticks / 3600, g.ticks / 60 % 60);
  lettering(font, time, (w - MeasureTextEx(font, time, 31, 1).x) / 2, 2, 31);
  plate(-14, h - 52, 220, 52, -15);
  lettering(font, "HP", 17, h - 47, 17, 1.4f);
  lettering(font, TextFormat("%d / 100", g.player.hp), 111, h - 48, 18);
  DrawRectangle(17, h - 21, 163, 7, {95, 94, 94, 255});
  DrawRectangle(17, h - 21, 163 * g.player.hp / 100, 7,
                g.player.hp <= 24 ? Color{161, 67, 73, 255} : white);
  plate(w - 259, h - 52, 280, 52, 15);
  pistolIcon(w - 225, h - 35);
  lettering(font, TextFormat("%02d / 08", g.pistol.rounds), w - 176, h - 40, 24,
            .5f);
  DrawRectangle(w - 96, h - 38, 1, 23, {114, 113, 114, 255});
  lettering(font, g.aim == Aim::Auto ? "AUTO" : "MANUAL", w - 83, h - 37, 19);
  if (g.pistol.reload > 0) {
    DrawRectangle(w - 176, h - 12, 64, 3, GRAY);
    DrawRectangle(w - 176, h - 12,
                  int(64 * (1 - g.pistol.reload / Pistol::reloadTime)), 3,
                  white);
  }
  if (debug) {
    DrawRectangle(12, 48, 277, 24, panel);
    lettering(font,
              TextFormat("%d FPS     XY %.1f, %.1f     ENT %d", GetFPS(),
                         g.player.pos.x, g.player.pos.y,
                         int(g.walkers.size() + 1)),
              20, 50, 15, .5f);
  }
  if (g.state != State::Playing) {
    int x = w / 2 - 163, y = h / 2 - 78;
    DrawRectangle(x, y, 326, 156, panel);
    lettering(font, g.state == State::Paused ? "PAUSED" : "RUN OVER", x + 19,
              y + 9, 32);
    lettering(font,
              TextFormat("Time %02d:%02d     Kills %d", g.ticks / 3600,
                         g.ticks / 60 % 60, g.kills),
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
