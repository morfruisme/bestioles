#include "render.h"
#include <cstdlib>

int pos_mod(int a, int b) {
  int r = a % b;
  return r < 0 ? r + b : r;
}

void render_hud(int frame) {
  for (int i = 0; i < 400; i++) {
    for (int j = 0; j < 300; j++) {
      Color color = {
        .r = (char8_t)(std::abs((i+frame) % 511 - 255)),
        .g = (char8_t)(std::abs((j+3*frame) % 511 - 255)),
        .b = (char8_t)(std::abs(pos_mod(i-j+2*frame, 511) -255)),
        .a = 255,
      };
      DrawPixel(i, j, color);
    }
  }
}
