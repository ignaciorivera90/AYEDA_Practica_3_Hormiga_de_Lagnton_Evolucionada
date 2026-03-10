#pragma once
#include "ant.h"

class CarnivoreAnt : public Ant {
 public:
  CarnivoreAnt(std::string rule,
               int x,
               int y,
               Direction dir,
               int life,
               int voracity,
               const char* color);

  int voracity() const { return voracity_; }

  void Step(Tape& tape) override;

 private:
  void MoveDiagonal(Tape& tape);

  int voracity_;
};