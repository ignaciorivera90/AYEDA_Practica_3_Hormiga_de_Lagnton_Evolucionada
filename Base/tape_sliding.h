#pragma once

#include "tape.h"
#include "sliding_vector.h"
#include "ant.h"

class TapeSliding : public Tape {
 public:
  TapeSliding(int sx, int sy, int colors);

  void HandleBorder(int& x, int& y, Direction& dir) override;

  uint8_t GetColor(int x, int y) const override;
  void SetColor(int x, int y, uint8_t c) override;

  int min_x() const override { return min_x_; }
  int max_x() const override { return max_x_; }
  int min_y() const override { return min_y_; }
  int max_y() const override { return max_y_; }

  int size_x() const override { return max_x_ - min_x_ + 1; }
  int size_y() const override { return max_y_ - min_y_ + 1; }

  int tape_type() const override { return 2; }

 private:
  SlidingVector<uint8_t> CreateEmptyRow() const;

  void ExpandLeft();
  void ExpandRight();
  void ExpandUp();
  void ExpandDown();

  int min_x_;
  int max_x_;
  int min_y_;
  int max_y_;

  SlidingVector<SlidingVector<uint8_t>> sliding_world_;
};