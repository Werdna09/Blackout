#include "rendering/View.hpp"
#include "ui/Hud.hpp"
#include <filesystem>
#include <raylib.h>
#include <string_view>
int main(int argc, char **argv) {
  const bool smoke = argc == 2 && std::string_view(argv[1]) == "--smoke";
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
  InitWindow(1360, 800, "BLACKOUT");
  if (!IsWindowReady())
    return 1;
  SetWindowMinSize(680, 360);
  SetExitKey(KEY_NULL);
  SetTargetFPS(60);
  const std::filesystem::path assets =
      std::filesystem::path(GetApplicationDirectory()) / "assets";
  Texture2D figures =
      LoadTexture((assets / "characters/atlas.png").string().c_str());
  Font hud =
      LoadFontEx((assets / "fonts/FiraSans-SemiBold.ttf").string().c_str(), 48,
                 nullptr, 0);
  if (!IsTextureValid(figures) || !IsFontValid(hud)) {
    TraceLog(LOG_ERROR, "Failed to load visual assets");
    if (IsTextureValid(figures))
      UnloadTexture(figures);
    if (IsFontValid(hud))
      UnloadFont(hud);
    CloseWindow();
    return 1;
  }
  SetTextureFilter(figures, TEXTURE_FILTER_BILINEAR);
  SetTextureFilter(hud.texture, TEXTURE_FILTER_BILINEAR);
  Game game;
  DistrictView view(game.map);
  StepClock clock;
  bool debug = false, click = false, reload = false;
  int frames = 0;
  while (!WindowShouldClose()) {
    if (game.state != State::Playing && IsKeyPressed(KEY_Q))
      break;
    if (IsKeyPressed(KEY_ESCAPE))
      game.pause();
    if (game.state == State::GameOver && IsKeyPressed(KEY_ENTER))
      game.restart();
    if (IsKeyPressed(KEY_F3))
      debug = !debug;
    if (IsKeyPressed(KEY_T))
      game.toggleAim();
    Vec center{GetScreenWidth() * .5f, GetScreenHeight() * .5f};
    IsoCamera camera{game.player.pos, center};
    if (game.state == State::Playing) {
      click |= IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
      reload |= IsKeyPressed(KEY_R);
      auto mouse = GetMousePosition();
      Input input{{float(IsKeyDown(KEY_D) - IsKeyDown(KEY_A)),
                   float(IsKeyDown(KEY_S) - IsKeyDown(KEY_W))},
                  camera.world({mouse.x, mouse.y}),
                  IsMouseButtonDown(MOUSE_BUTTON_LEFT),
                  false};
      int steps = clock.advance(GetFrameTime());
      for (int i = 0; i < steps; ++i) {
        Input step = input;
        step.fire |= click;
        step.refill = reload;
        game.tick(step);
        click = reload = false;
      }
    } else {
      clock.remainder = 0;
      click = reload = false;
    }
    camera.focus = game.player.pos;
    BeginDrawing();
    view.draw(game, camera, figures);
    drawHud(game, hud, debug);
    EndDrawing();
    if (smoke && ++frames == 120)
      break;
  }
  UnloadTexture(figures);
  UnloadFont(hud);
  CloseWindow();
  return 0;
}
