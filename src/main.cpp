#include <raylib.h>

int main() {
  InitWindow(100, 100, "bestioles");

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(BLUE);
    EndDrawing();
  }
    
  return 0;
}
