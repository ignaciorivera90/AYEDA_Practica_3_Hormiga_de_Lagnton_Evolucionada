#pragma once
#include "tape.h"
#include "ant.h"

class TapePeriodic : public Tape {
 public:
  TapePeriodic(int sx, int sy, int colors);
  void HandleBorder(int& x, int& y, Direction& dir) override;
  int tape_type() const override { return 0; }
};