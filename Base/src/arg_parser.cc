#include "arg_parser.h"
#include <iostream>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>

bool FileExists(const std::string& filename) {
  std::ifstream file(filename);
  return file.good();
}

void PrintFormatINPUT() {
  std::cout << "\n==============================\n";
  std::cout << "    PRACTICA 3 - AYEDA\n";
  std::cout << " Hormiga de Langton Extendida\n";
  std::cout << "==============================\n\n";

  std::cout << "Formato del fichero de entrada:\n\n";

  std::cout << "Linea 1:\n";
  std::cout << "  sizeX sizeY numColors tapeType\n";
  std::cout << "  - sizeX: numero de columnas\n";
  std::cout << "  - sizeY: numero de filas\n";
  std::cout << "  - numColors: numero total de colores (2..4)\n";
  std::cout << "  - tapeType:\n";
  std::cout << "      0 = periodica\n";
  std::cout << "      1 = reflectora\n";
  std::cout << "      2 = deslizante\n\n";

  std::cout << "Linea 2:\n";
  std::cout << "  H-RULE x y ORIENT [life] ; C-RULE x y ORIENT [life] [voracity] ; ...\n";
  std::cout << "  - H-RULE: hormiga herbivora con regla (ej: H-DDII)\n";
  std::cout << "  - C-RULE: hormiga carnivora con regla (ej: C-IDID)\n";
  std::cout << "  - x y: posicion inicial\n";
  std::cout << "  - ORIENT: direccion inicial (^ v < >)\n";
  std::cout << "  - life: opcional, por defecto 30\n";
  std::cout << "  - voracity: opcional para carnivoras, por defecto 20\n";
  std::cout << "  - Las hormigas se separan con ';'\n\n";

  std::cout << "Lineas siguientes (opcional):\n";
  std::cout << "  x y color\n";
  std::cout << "  - Define celdas con color distinto de 0\n";
  std::cout << "  - color debe estar en el rango [0, numColors-1]\n\n";

  std::cout << "Ejemplo:\n";
  std::cout << "  7 7 4 2\n";
  std::cout << "  H-DDII 3 3 > 30 ; C-IDID 5 5 ^ 40 25\n";
  std::cout << "  1 1 1\n";
  std::cout << "  2 2 2\n";
  std::cout << "  4 4 3\n\n";
}

std::string ArgParser::Parse(int argc, char* argv[]) {
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--help") == 0 || std::strcmp(argv[i], "-h") == 0) {
      PrintHelp(argv[0]);
      return "";
    }
  }

  if (argc != 2) {
    throw std::invalid_argument("Numero de argumentos invalido.");
  }

  const std::string input_file = argv[1];
  if (!FileExists(input_file)) {
    throw std::runtime_error("El fichero de entrada no existe o no se puede abrir: " + input_file);
  }

  return input_file;
}

void ArgParser::PrintUsage(const char* progname) {
  std::cout << "Uso: " << progname << " input.txt\n"
            << "Pruebe con --help o -h para mas informacion.\n";
}

void ArgParser::PrintHelp(const char* progname) {
  std::cout << "Simulador del comportamiento de la hormiga de Langton\n"
            << "Uso: " << progname << " input.txt\n";
  PrintFormatINPUT();
}