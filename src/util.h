#pragma once

#include <cstdint>

class Point {
  const int32_t precision = 10;
  int32_t _x;
  int32_t _y;

  Point() = default;
  static Point raw(int32_t x, int32_t y);
  
public:
  Point(int32_t x, int32_t y);

  int32_t x() { return _x >> precision; }
  int32_t y() { return _y >> precision; }

  Point operator+(const Point& p) const { return raw(this->_x + p._x, this->_y + p._y); }
  Point operator-(const Point& p) const { return raw(this->_x - p._x, this->_y - p._y); }
  Point operator*(int32_t x) const { return raw(this->_x * x, this->_y * x); }
  Point operator/(int32_t x) const { return raw(this->_x / x, this->_y / x); }
  friend Point operator*(int32_t x, const Point& p);
};

inline Point operator*(int32_t x, const Point& p) { return Point::raw(x * p._x, x * p._y); }
