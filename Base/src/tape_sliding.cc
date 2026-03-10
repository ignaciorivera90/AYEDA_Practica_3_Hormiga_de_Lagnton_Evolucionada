#include "tape_sliding.h"
#include "ant_exception.h"

TapeSliding::TapeSliding(int sx, int sy, int colors)
    : Tape(sx, sy, colors),
      min_x_(0),
      max_x_(sx - 1),
      min_y_(0),
      max_y_(sy - 1),
      sliding_world_(0, sy - 1, SlidingVector<uint8_t>()) {
  for (int y = min_y_; y <= max_y_; ++y) {
    sliding_world_[y] = SlidingVector<uint8_t>(min_x_, max_x_, 0);
  }
}

SlidingVector<uint8_t> TapeSliding::CreateEmptyRow() const {
  return SlidingVector<uint8_t>(min_x_, max_x_, 0);
}

void TapeSliding::ExpandLeft() {
  int new_x = min_x_ - 1;
  for (int y = min_y_; y <= max_y_; ++y) {
    sliding_world_[y].ExpandToInclude(new_x, 0);
  }
  min_x_ = new_x;
}

void TapeSliding::ExpandRight() {
  int new_x = max_x_ + 1;
  for (int y = min_y_; y <= max_y_; ++y) {
    sliding_world_[y].ExpandToInclude(new_x, 0);
  }
  max_x_ = new_x;
}

void TapeSliding::ExpandUp() {
  int new_y = min_y_ - 1;
  sliding_world_.ExpandToInclude(new_y, CreateEmptyRow());
  sliding_world_[new_y] = CreateEmptyRow();
  min_y_ = new_y;
}

void TapeSliding::ExpandDown() {
  int new_y = max_y_ + 1;
  sliding_world_.ExpandToInclude(new_y, CreateEmptyRow());
  sliding_world_[new_y] = CreateEmptyRow();
  max_y_ = new_y;
}

void TapeSliding::HandleBorder(int& x, int& y, Direction&) {
  while (x < min_x_) ExpandLeft();
  while (x > max_x_) ExpandRight();
  while (y < min_y_) ExpandUp();
  while (y > max_y_) ExpandDown();
}

uint8_t TapeSliding::GetColor(int x, int y) const {
  if (y < min_y_ || y > max_y_ || x < min_x_ || x > max_x_) {
    throw AntException("Sliding GetColor out of bounds");
  }
  return sliding_world_[y][x];
}

void TapeSliding::SetColor(int x, int y, uint8_t c) {
  if (c >= static_cast<uint8_t>(num_colors_)) {
    throw AntException("Color out of range");
  }
  while (x < min_x_) ExpandLeft();
  while (x > max_x_) ExpandRight();
  while (y < min_y_) ExpandUp();
  while (y > max_y_) ExpandDown();

  sliding_world_[y][x] = c;
}