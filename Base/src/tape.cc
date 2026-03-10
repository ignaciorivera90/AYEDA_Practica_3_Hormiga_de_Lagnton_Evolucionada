#include "tape.h"
#include "ant_exception.h"

Tape::Tape(int sx, int sy, int colors)
    : size_x_(sx),
      size_y_(sy),
      num_colors_(colors),
      world_(sy, std::vector<uint8_t>(sx, 0)) {
  if (sx <= 0 || sy <= 0) {
    throw AntException("Tape size must be positive");
  }
  if (colors < 2 || colors > 4) {
    throw AntException("Number of colors must be between 2 and 4");
  }
}

uint8_t Tape::GetColor(int x, int y) const {
  if (x < 0 || x >= size_x_ || y < 0 || y >= size_y_) {
    throw AntException("GetColor out of bounds");
  }
  return world_[y][x];
}

void Tape::SetColor(int x, int y, uint8_t c) {
  if (x < 0 || x >= size_x_ || y < 0 || y >= size_y_) {
    throw AntException("SetColor out of bounds");
  }
  if (c >= static_cast<uint8_t>(num_colors_)) {
    throw AntException("Color out of range");
  }
  world_[y][x] = c;
}

uint8_t Tape::NextColor(uint8_t c) const {
  return static_cast<uint8_t>((c + 1) % num_colors_);
}