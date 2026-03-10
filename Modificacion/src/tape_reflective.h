#pragma once
#include "tape.h"
#include "ant.h"

class TapeReflective : public Tape {
 public:
  TapeReflective(int sx, int sy, int colors);
  void HandleBorder(int& x, int& y, Direction& dir) override;
  int tape_type() const override { return 1; }
};