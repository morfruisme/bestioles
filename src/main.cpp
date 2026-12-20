#include "render.h"
#include "main.h"

bool quit = false;

int main() {
  ClockThread c;
  RenderThread<RENDER_RATE> r(c);

  c.start();
  r.start();
  
  return 0;
}
