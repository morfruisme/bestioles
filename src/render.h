#pragma once

#include <cstdint>
#include <raylib.h>

#include "game.h"



void render_hud(int frame);

namespace render {
  void inline init() {
    InitWindow(WIDTH, HEIGHT, "bestioles");
  }

  bool inline render(int32_t frame) {
      BeginDrawing();
      ClearBackground(WHITE);
      render_hud(frame);
      EndDrawing();

      if (WindowShouldClose()) {
        CloseWindow();
        return true;
      }
      return false;
  }
}
