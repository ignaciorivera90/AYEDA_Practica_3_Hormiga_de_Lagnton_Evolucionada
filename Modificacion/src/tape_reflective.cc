#include "tape_reflective.h"

TapeReflective::TapeReflective(int sx, int sy, int colors)
    : Tape(sx, sy, colors) {}

void TapeReflective::HandleBorder(int& x, int& y, Direction& dir) {
  if (x < 0) {
    x = 0;
    dir = Direction::Right;
  } else if (x >= size_x_) {
    x = size_x_ - 1;
    dir = Direction::Left;
  }

  if (y < 0) {
    y = 0;
    dir = Direction::Down;
  } else if (y >= size_y_) {
    y = size_y_ - 1;
    dir = Direction::Up;
  }
}