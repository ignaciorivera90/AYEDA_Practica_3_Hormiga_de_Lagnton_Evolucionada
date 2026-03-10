#pragma once

#include <string>
#include <vector>

#include "ant.h"
#include "tape.h"

class Simulator {
 public:
  explicit Simulator(const std::string& input_file);
  ~Simulator();

  void Run();

 private:
  Direction ParseDir(char c) const;
  void LoadFromFile(const std::string& input_file);

  void StepAll();
  void ResolveInteractions();
  void RemoveDeadAnts();

  const char* BgForCell(int color) const;
  void Print() const;

  void ClearScreen() const;
  void SaveToFile(const std::string& output_file) const;

  void MenuLoop();

  int ReadInt(const std::string& msg) const;
  unsigned long ReadULong(const std::string& msg) const;
  std::string ReadLine(const std::string& msg) const;
  int ReadUserActionStep() const;
  bool AskYesNo(const std::string& msg) const;

  Tape* tape_;
  std::vector<Ant*> ants_;
  unsigned long steps_done_;
  bool finished_;
};