#pragma once

#include <cstdint>
#include <vector>
#include "ant.h"

class Tape {
 public:
  Tape(int sx, int sy, int colors);
  virtual ~Tape() = default;

  virtual void HandleBorder(int& x, int& y, Direction& dir) = 0;

  virtual uint8_t GetColor(int x, int y) const;
  virtual void SetColor(int x, int y, uint8_t c);

  uint8_t NextColor(uint8_t c) const;

  virtual int min_x() const { return 0; }
  virtual int max_x() const { return size_x_ - 1; }
  virtual int min_y() const { return 0; }
  virtual int max_y() const { return size_y_ - 1; }

  virtual int size_x() const { return size_x_; }
  virtual int size_y() const { return size_y_; }

  int num_colors() const { return num_colors_; }

  virtual int tape_type() const = 0;  // 0 periodic, 1 reflective, 2 sliding

 protected:
  int size_x_;
  int size_y_;
  int num_colors_;
  std::vector<std::vector<uint8_t>> world_;
};