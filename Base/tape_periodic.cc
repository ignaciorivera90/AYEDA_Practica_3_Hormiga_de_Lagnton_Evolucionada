#include "tape_periodic.h"

TapePeriodic::TapePeriodic(int sx, int sy, int colors)
    : Tape(sx, sy, colors) {}

void TapePeriodic::HandleBorder(int& x, int& y, Direction&) {
  if (x < 0) x = size_x_ - 1;
  if (x >= size_x_) x = 0;
  if (y < 0) y = size_y_ - 1;
  if (y >= size_y_) y = 0;
}