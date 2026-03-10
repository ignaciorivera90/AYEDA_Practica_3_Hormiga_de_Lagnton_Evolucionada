#include "ant.h"
#include "tape.h"

Ant::Ant(std::string type,
         std::string rule,
         int x,
         int y,
         Direction dir,
         int life,
         const char* color)
    : type_(std::move(type)),
      rule_(std::move(rule)),
      x_(x),
      y_(y),
      dir_(dir),
      lifetime_(life),
      color_(color) {}

char Ant::Symbol() const {
  switch (dir_) {
    case Direction::Up: return '^';
    case Direction::Right: return '>';
    case Direction::Down: return 'v';
    case Direction::Left: return '<';
  }
  return '?';
}

void Ant::TurnRight() {
  dir_ = static_cast<Direction>((static_cast<int>(dir_) + 1) % 4);
}

void Ant::TurnLeft() {
  dir_ = static_cast<Direction>((static_cast<int>(dir_) + 3) % 4);
}

void Ant::MoveForward(Tape& tape) {
  int nx = x_;
  int ny = y_;

  switch (dir_) {
    case Direction::Up:    ny--; break;
    case Direction::Right: nx++; break;
    case Direction::Down:  ny++; break;
    case Direction::Left:  nx--; break;
  }

  tape.HandleBorder(nx, ny, dir_);
  x_ = nx;
  y_ = ny;
}