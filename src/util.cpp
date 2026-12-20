#include "util.h"

Point Point::raw(int32_t x, int32_t y) {
  Point p;
  p._x = x;
  p._y = y;
  return p;
}

Point::Point(int32_t x, int32_t y) {
   this->_x = x << precision;
   this->_y = y << precision;
}
