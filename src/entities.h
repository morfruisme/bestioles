#pragma once

#include "util.h"

class Entity {
public:
  Point pos;
  int32_t speed;
  Point vel{0, 0};
  
  Point dir{1, 0};

  Entity(Point pos, uint32_t speed) : pos(pos), speed(speed) {}
};

class Spider : Entity {
  public:
  void draw(uint32_t tick);
};
