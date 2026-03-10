#include "herbivore_ant.h"
#include "tape.h"

HerbivoreAnt::HerbivoreAnt(std::string rule,
                           int x,
                           int y,
                           Direction dir,
                           int life,
                           const char* color)
    : Ant("H", std::move(rule), x, y, dir, life, color) {}

void HerbivoreAnt::Step(Tape& tape) {
  uint8_t c = tape.GetColor(x_, y_);

  if (rule_[c] == 'D') TurnRight();
  else TurnLeft();

  tape.SetColor(x_, y_, tape.NextColor(c));
  MoveForward(tape);

  lifetime_--;
  lifetime_ += c;
}