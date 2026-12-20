#pragma once

#include <raylib.h>

#include "main.h"



void render_hud(int frame);

template<uint32_t rate>
class RenderThread : public FixedRateThread<rate> {
  int frame = 0;
  
  void run() override { 
    InitWindow(WIDTH, HEIGHT, "bestioles");

    while (!quit && !WindowShouldClose()) {
      this->sem.acquire();
    
      BeginDrawing();
      ClearBackground(WHITE);
      render_hud(frame);
      EndDrawing();

      frame++;
    }

    CloseWindow();
    quit = true;
  }

  public:
  RenderThread(ClockThread& c) : FixedRateThread<rate>(c) {}
};



