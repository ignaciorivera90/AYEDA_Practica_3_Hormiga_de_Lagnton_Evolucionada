#pragma once
#include <string>
#include <cstdint>

class Tape;

enum class Direction { Up, Right, Down, Left };

class Ant {
 public:
  Ant(std::string type,
      std::string rule,
      int x,
      int y,
      Direction dir,
      int life,
      const char* color);

  virtual ~Ant() = default;

  virtual void Step(Tape& tape) = 0;

  const std::string& type() const { return type_; }
  const std::string& rule() const { return rule_; }

  int x() const { return x_; }
  int y() const { return y_; }
  int life() const { return lifetime_; }

  Direction dir() const { return dir_; }
  const char* color() const { return color_; }

  bool IsDead() const { return lifetime_ <= 0; }

  void IncreaseLife(int value) { lifetime_ += value; }
  void DecreaseLife(int value) { lifetime_ -= value; }

  char Symbol() const;

 protected:
  void TurnRight();
  void TurnLeft();
  void MoveForward(Tape& tape);

  std::string type_;
  std::string rule_;
  int x_;
  int y_;
  Direction dir_;
  int lifetime_;
  const char* color_;
};