#include "simulator.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "ant_exception.h"
#include "carnivore_ant.h"
#include "colors.h"
#include "herbivore_ant.h"
#include "tape_periodic.h"
#include "tape_reflective.h"
#include "tape_sliding.h"

#include "color_exception.h"

Simulator::Simulator(const std::string& input_file)
    : tape_(nullptr),
      steps_done_(0),
      finished_(false) {
  LoadFromFile(input_file);
}

Simulator::~Simulator() {
  for (Ant* a : ants_) delete a;
  ants_.clear();
  delete tape_;
  tape_ = nullptr;
}

Direction Simulator::ParseDir(char c) const {
  switch (c) {
    case '^': return Direction::Up;
    case '>': return Direction::Right;
    case 'v': return Direction::Down;
    case '<': return Direction::Left;
    default: throw AntException("Invalid orientation char (use ^ > v <)");
  }
}

void Simulator::LoadFromFile(const std::string& input_file) {
  std::ifstream in(input_file);
  if (!in) throw AntException("Cannot open input file: " + input_file);

  std::string line;
  int ncolors;
  // Línea 1: sizeX sizeY numColors tapeType
  if (!std::getline(in, line)) throw AntException("Missing line 1");
  {
    std::istringstream iss(line);
    int sx, sy, tape_type;
    if (!(iss >> sx >> sy >> ncolors >> tape_type)) {
      throw AntException("Bad line 1 format");
    }

    switch (tape_type) {
      case 0:
        tape_ = new TapePeriodic(sx, sy, ncolors);
        break;
      case 1:
        tape_ = new TapeReflective(sx, sy, ncolors);
        break;
      case 2:
        tape_ = new TapeSliding(sx, sy, ncolors);
        break;
      default:
        throw AntException("Unknown tape type. Use 0, 1 or 2");
    }
  }

  // Línea 2: H-RULE x y ORIENT [life] ; C-RULE x y ORIENT [life] [voracity] ; ...
  if (!std::getline(in, line)) throw AntException("Missing line 2");
  {
    const char* herb_color = YELLOW;
    const char* carn_color = RED;

    std::istringstream all(line);
    std::string token;
    while (std::getline(all, token, ';')) {
      std::istringstream iss(token);
      std::string type_rule;
      int x, y;
      char orient;

      if (!(iss >> type_rule >> x >> y >> orient)) continue;

      if (x < tape_->min_x() || x > tape_->max_x() ||
          y < tape_->min_y() || y > tape_->max_y()) {
        throw AntException("Ant out of bounds in input");
      }

      if (type_rule[1] != '-') {
        throw AntException("Invalid ant format. Use H-RULE or C-RULE");
      }

      if (type_rule.size() < ncolors + 2 || type_rule.size() > ncolors + 2) {
        throw ColorException("Ingresando una  hormiga a un mundo donde no corresponde, respetar el numero de colores del mundo");
      }

      char ant_kind = type_rule[0];
      std::string rule = type_rule.substr(2);

      if (rule.size() < 2 || rule.size() > 4) {
        throw AntException("Rule length must be between 2 and 4");
      }
      if (static_cast<int>(rule.size()) != tape_->num_colors()) {
        throw AntException("Rule length must match numColors");
      }

      for (char c : rule) {
        if (c != 'D' && c != 'I') {
          throw AntException("Rule must contain only D or I");
        }
      }

      Direction dir = ParseDir(orient);

      if (ant_kind == 'H') {
        int life = 30;
        iss >> life;
        ants_.push_back(new HerbivoreAnt(rule, x, y, dir, life, herb_color));
      } else if (ant_kind == 'C') {
        int life = 30;
        int voracity = 20;
        iss >> life;
        iss >> voracity;
        ants_.push_back(new CarnivoreAnt(rule, x, y, dir, life, voracity, carn_color));
      } else {
        throw AntException("Unknown ant kind. Use H or C");
      }
    }

    if (ants_.empty()) {
      throw AntException("No ants defined in line 2");
    }
  }

  // Líneas restantes: x y color
  while (std::getline(in, line)) {
    if (line.empty()) continue;
    std::istringstream iss(line);
    int x, y, col;
    if (!(iss >> x >> y >> col)) continue;

    if (col < 0 || col >= tape_->num_colors()) {
      throw AntException("Cell color out of range");
    }

    tape_->SetColor(x, y, static_cast<uint8_t>(col));
  }
}

const char* Simulator::BgForCell(int color) const {
  switch (color % 8) {
    case 0: return BG_WHITE;
    case 1: return BG_BLACK;
    case 2: return BG_GREEN;
    case 3: return BG_YELLOW;
    case 4: return BG_BLUE;
    case 5: return BG_MAGENTA;
    case 6: return BG_CYAN;
    case 7: return BG_ROSE;
  }
  return BG_WHITE;
}

void Simulator::Print() const {
  int minx = tape_->min_x();
  int maxx = tape_->max_x();
  int miny = tape_->min_y();
  int maxy = tape_->max_y();

  int width = maxx - minx + 1;
  int height = maxy - miny + 1;

  std::vector<std::vector<int>> count(height, std::vector<int>(width, 0));
  std::vector<std::vector<const Ant*>> first(height, std::vector<const Ant*>(width, nullptr));

  for (const Ant* a : ants_) {
    if (a->x() < minx || a->x() > maxx || a->y() < miny || a->y() > maxy) continue;
    int ix = a->x() - minx;
    int iy = a->y() - miny;
    count[iy][ix]++;
    if (count[iy][ix] == 1) first[iy][ix] = a;
  }

  std::cout << GRAY << "Steps: " << steps_done_ << RESET << "\n";
  std::cout << GRAY << "World X:[" << minx << "," << maxx << "]  "
            << "Y:[" << miny << "," << maxy << "]  "
            << "Ants alive: " << ants_.size()
            << RESET << "\n\n";

  for (int y = miny; y <= maxy; ++y) {
    for (int x = minx; x <= maxx; ++x) {
      int ix = x - minx;
      int iy = y - miny;
      const char* bg = BgForCell(tape_->GetColor(x, y));

      if (count[iy][ix] >= 2) {
        std::cout << bg << WHITE << "* " << RESET;
      } else if (count[iy][ix] == 1) {
        const Ant* a = first[iy][ix];
        std::cout << bg << a->color() << a->Symbol() << ' ' << RESET;
      } else {
        std::cout << bg << "  " << RESET;
      }
    }
    std::cout << "\n";
  }

  std::cout << "\n" << GRAY
            << "Legend: herbivore=" << YELLOW << "H-like arrow" << GRAY
            << ", carnivore=" << RED << "C-like arrow" << GRAY
            << ", collision=*"
            << RESET << "\n";
}

void Simulator::ResolveInteractions() {
  std::vector<Ant*> newborns;

  for (size_t i = 0; i < ants_.size(); ++i) {
    if (ants_[i]->IsDead()) continue;

    for (size_t j = i + 1; j < ants_.size(); ++j) {
      if (ants_[j]->IsDead()) continue;

      if (ants_[i]->x() != ants_[j]->x() || ants_[i]->y() != ants_[j]->y()) {
        continue;
      }

      HerbivoreAnt* h1 = dynamic_cast<HerbivoreAnt*>(ants_[i]);
      HerbivoreAnt* h2 = dynamic_cast<HerbivoreAnt*>(ants_[j]);
      CarnivoreAnt* c1 = dynamic_cast<CarnivoreAnt*>(ants_[i]);
      CarnivoreAnt* c2 = dynamic_cast<CarnivoreAnt*>(ants_[j]);

      // Carnívora + Herbívora
      if (c1 && h2) {
        int damage = (h2->life() * c1->voracity()) / 100;
        if (damage < 1) damage = 1;

        h2->DecreaseLife(damage);
        c1->IncreaseLife(damage);
      }
      else if (h1 && c2) {
        int damage = (h1->life() * c2->voracity()) / 100;
        if (damage < 1) damage = 1;

        h1->DecreaseLife(damage);
        c2->IncreaseLife(damage);
      }

      // Carnívora + Carnívora
      else if (c1 && c2) {
        if (c1->voracity() > c2->voracity()) {
          int damage = (c2->life() * c1->voracity()) / 100;
          if (damage < 1) damage = 1;

          c2->DecreaseLife(damage);
          c1->IncreaseLife(damage);
        } 
        else if (c2->voracity() > c1->voracity()) {
          int damage = (c1->life() * c2->voracity()) / 100;
          if (damage < 1) damage = 1;

          c1->DecreaseLife(damage);
          c2->IncreaseLife(damage);
        }
      }

    }
  }

}

void Simulator::RemoveDeadAnts() {
  std::vector<Ant*> alive;
  for (Ant* a : ants_) {
    if (a->IsDead()) {
      delete a;
    } else {
      alive.push_back(a);
    }
  }
  ants_ = std::move(alive);
  if (ants_.empty()) finished_ = true;
}

void Simulator::StepAll() {
  for (Ant* a : ants_) {
    if (!a->IsDead()) {
      a->Step(*tape_);
    }
  }

  ResolveInteractions();
  RemoveDeadAnts();
  steps_done_++;
}

void Simulator::ClearScreen() const {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void Simulator::SaveToFile(const std::string& output_file) const {
  std::ofstream out(output_file);
  if (!out) throw AntException("Cannot open output file: " + output_file);

  out << tape_->size_x() << ' '
      << tape_->size_y() << ' '
      << tape_->num_colors() << ' '
      << tape_->tape_type() << "\n";

  for (size_t i = 0; i < ants_.size(); ++i) {
    const Ant* a = ants_[i];
    const CarnivoreAnt* c = dynamic_cast<const CarnivoreAnt*>(a);

    if (c) {
      out << "C-" << a->rule() << ' '
          << a->x() << ' '
          << a->y() << ' '
          << a->Symbol() << ' '
          << a->life() << ' '
          << c->voracity();
    } else {
      out << "H-" << a->rule() << ' '
          << a->x() << ' '
          << a->y() << ' '
          << a->Symbol() << ' '
          << a->life();
    }

    if (i + 1 != ants_.size()) out << " ; ";
  }
  out << "\n";

  for (int y = tape_->min_y(); y <= tape_->max_y(); ++y) {
    for (int x = tape_->min_x(); x <= tape_->max_x(); ++x) {
      int cell = tape_->GetColor(x, y);
      if (cell != 0) {
        out << x << ' ' << y << ' ' << cell << "\n";
      }
    }
  }
}

int Simulator::ReadInt(const std::string& msg) const {
  while (true) {
    std::cout << msg;
    std::string line;
    std::getline(std::cin, line);
    if (line.empty()) continue;

    std::istringstream iss(line);
    int value;
    if (iss >> value) return value;

    std::cout << RED << "Entrada no valida.\n" << RESET;
  }
}

unsigned long Simulator::ReadULong(const std::string& msg) const {
  while (true) {
    std::cout << msg;
    std::string line;
    std::getline(std::cin, line);
    if (line.empty()) continue;

    std::istringstream iss(line);
    unsigned long value;
    if (iss >> value) return value;

    std::cout << RED << "Entrada no valida.\n" << RESET;
  }
}

std::string Simulator::ReadLine(const std::string& msg) const {
  std::cout << msg;
  std::string s;
  std::getline(std::cin, s);
  return s;
}

int Simulator::ReadUserActionStep() const {
  std::string line;
  std::getline(std::cin, line);

  if (line.empty()) return 2;
  if (line.size() == 1 && (line[0] == 'q' || line[0] == 'Q')) return 1;
  return 0;
}

bool Simulator::AskYesNo(const std::string& msg) const {
  while (true) {
    std::cout << msg << " (s/n): ";
    std::string line;
    std::getline(std::cin, line);
    if (line.empty()) continue;

    char c = static_cast<char>(std::tolower(line[0]));
    if (c == 's') return true;
    if (c == 'n') return false;

    std::cout << RED << "Respuesta no valida.\n" << RESET;
  }
}

void Simulator::MenuLoop() {
  while (true) {
    ClearScreen();

    std::cout << "\n===== Hormiga de Langton - Practica 3 =====\n";
    std::cout << "1) Mostrar estado actual del mundo\n";
    std::cout << "2) Mostrar recorrido paso a paso (ENTER / q)\n";
    std::cout << "3) Ejecutar n pasos\n";
    std::cout << "4) Guardar estado\n";
    std::cout << "0) Salir\n";
    std::cout << "===========================================\n";

    int op = ReadInt("Introduce un numero > ");
    ClearScreen();

    if (op == 1) {
      Print();
      std::cout << "\nPulsa ENTER para continuar...";
      std::string dummy;
      std::getline(std::cin, dummy);
      continue;
    }

    if (op == 2) {
      while (true) {
        ClearScreen();
        Print();
        std::cout << "\nPulsa ENTER para el siguiente paso, o 'q' + ENTER para volver al menu: ";
        int action = ReadUserActionStep();

        if (action == 1) break;
        if (action == 2) {
          StepAll();
        } else {
          std::cout << RED << "Opcion no valida.\n" << RESET;
          std::cout << "Pulsa ENTER para continuar...";
          std::string dummy;
          std::getline(std::cin, dummy);
          continue;
        }

        if (finished_) {
          ClearScreen();
          Print();
          std::cout << "\n[FIN] No quedan hormigas vivas.\n";

          if (AskYesNo("¿Deseas guardar el estado final?")) {
            std::string out = ReadLine("Fichero de salida: ");
            if (!out.empty()) SaveToFile(out);
          }

          std::cout << "Pulsa ENTER para salir...";
          std::string dummy;
          std::getline(std::cin, dummy);
          return;
        }
      }
      continue;
    }

    if (op == 3) {
      unsigned long n = ReadULong("N pasos: ");
      for (unsigned long i = 0; i < n && !finished_; ++i) {
        StepAll();
      }

      ClearScreen();
      Print();

      if (finished_) {
        std::cout << "\n[FIN] No quedan hormigas vivas.\n";
        if (AskYesNo("¿Deseas guardar el estado final?")) {
          std::string out = ReadLine("Fichero de salida: ");
          if (!out.empty()) SaveToFile(out);
        }
        std::cout << "Pulsa ENTER para salir...";
        std::string dummy;
        std::getline(std::cin, dummy);
        return;
      }

      std::cout << "\nPulsa ENTER para continuar y volver al menu...";
      std::string dummy;
      std::getline(std::cin, dummy);
      continue;
    }

    if (op == 4) {
      Print();
      std::string out = ReadLine("\nFichero de salida: ");
      if (out.empty()) {
        std::cout << "Nombre vacio. No se guarda.\n";
      } else {
        SaveToFile(out);
        std::cout << "Estado guardado en '" << out << "'\n";
      }

      std::cout << "Pulsa ENTER para volver al menu...";
      std::string dummy;
      std::getline(std::cin, dummy);
      continue;
    }

    if (op == 0) {
      Print();
      if (AskYesNo("\n¿Deseas guardar el estado final antes de salir?")) {
        std::string out = ReadLine("Fichero de salida: ");
        if (!out.empty()) {
          SaveToFile(out);
          std::cout << "Estado guardado en '" << out << "'\n";
        }
      }

      std::cout << "Pulsa ENTER para salir...";
      std::string dummy;
      std::getline(std::cin, dummy);
      return;
    }

    std::cout << RED << "\nOpcion no valida.\n" << RESET;
    std::cout << "Pulsa ENTER para continuar...";
    std::string dummy;
    std::getline(std::cin, dummy);
  }
}

void Simulator::Run() {
  finished_ = ants_.empty();
  MenuLoop();
}