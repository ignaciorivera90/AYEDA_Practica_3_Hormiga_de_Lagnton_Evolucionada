#include "carnivore_ant.h"
#include "tape.h"

CarnivoreAnt::CarnivoreAnt(std::string rule,
                           int x,
                           int y,
                           Direction dir,
                           int life,
                           int voracity,
                           const char* color)
    : Ant("C", std::move(rule), x, y, dir, life, color),
      voracity_(voracity) {}

void CarnivoreAnt::MoveDiagonal(Tape& tape) {
  int nx = x_;
  int ny = y_;

  switch (dir_) {
    case Direction::Up:
      nx--;
      ny--;
      break;
    case Direction::Right:
      nx++;
      ny--;
      break;
    case Direction::Down:
      nx++;
      ny++;
      break;
    case Direction::Left:
      nx--;
      ny++;
      break;
  }

  tape.HandleBorder(nx, ny, dir_);
  x_ = nx;
  y_ = ny;
}

void CarnivoreAnt::Step(Tape& tape) {
  uint8_t c = tape.GetColor(x_, y_);

  if (rule_[c] == 'D') TurnRight();
  else TurnLeft();

  tape.SetColor(x_, y_, tape.NextColor(c));
  MoveDiagonal(tape);

  lifetime_--;
}