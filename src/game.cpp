#include "engine.h"
#include "render.h"
#include "game.h"



int main() {
  Engine e;
  e.subscribe<RENDER_RATE>(render::init, render::render);
  e.start();

  return 0;
}
