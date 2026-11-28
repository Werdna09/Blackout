// Optional integration test. Compare the same street with and without a
// Walker. Only pixels above its feet count, so a contact shadow cannot pass.
#include "rendering/View.hpp"
#include <iostream>

static int changedPixels(Game &game, const DistrictView &view, Texture2D atlas,
                         RenderTexture2D target, Vec pos) {
  IsoCamera camera{pos, {320, 240}};
  auto capture = [&] {
    BeginTextureMode(target);
    view.draw(game, camera, atlas);
    EndTextureMode();
    Image image = LoadImageFromTexture(target.texture);
    ImageFlipVertical(&image);
    return image;
  };
  game.walkers.clear();
  Image empty = capture();
  game.walkers.push_back(Walker{pos});
  Image occupied = capture();
  int changed = 0;
  for (int y = 198; y < 235; ++y)
    for (int x = 302; x <= 338; ++x) {
      Color a = GetImageColor(empty, x, y), b = GetImageColor(occupied, x, y);
      if (std::abs(int(a.r) - int(b.r)) > 8)
        ++changed;
    }
  UnloadImage(empty);
  UnloadImage(occupied);
  return changed;
}
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(640, 480, "BLACKOUT depth test");
  if (!IsWindowReady())
    return 1;
  Texture2D atlas = LoadTexture(argv[1]);
  RenderTexture2D target = LoadRenderTexture(640, 480);
  Game game;
  DistrictView view(game.map);
  auto &house = game.map.blocks.front();
  Vec near = house.world({0, house.half.y + .7f}),
      far = house.world({0, -house.half.y - .7f});
  int visible = changedPixels(game, view, atlas, target, near);
  int hidden = changedPixels(game, view, atlas, target, far);
  std::cout << "Changed body pixels in front " << visible << ", behind "
            << hidden << '\n';
  UnloadRenderTexture(target);
  UnloadTexture(atlas);
  CloseWindow();
  return visible > 60 && hidden == 0 ? 0 : 1;
}
