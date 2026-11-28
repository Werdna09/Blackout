#pragma once
#include "core/Game.hpp"
#include <raylib.h>
void drawHud(const Game &game, Font font, bool debug);
int readUpgradeChoice();
