#pragma once
#include "ant.h"

class HerbivoreAnt : public Ant {
 public:
  HerbivoreAnt(std::string rule,
               int x,
               int y,
               Direction dir,
               int life,
               const char* color);

  void Step(Tape& tape) override;
};