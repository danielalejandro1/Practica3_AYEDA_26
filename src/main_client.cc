// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 01/03/2026
// Archivo main_client.cc: programa principal.

#include <iostream>
#include <string>

#include "ant.h"
#include "exceptions.h"
#include "simulator.h"
#include "tape.h"

void Usage(int argc, char* argv[]) {
  if (argc >= 2 && std::string(argv[1]) == "--help") {
    std::cout <<
      "\nSimulacion de la Hormiga de Langton Evolucionada (Practica 3)\n\n"
      "Modo de empleo:\n"
      "  ./Langton ./test_files/<fichero> [tipo_cinta]\n\n"
      "  <fichero>    Fichero de inicializacion de la simulación.\n"
      "  [tipo_cinta] Condicion de frontera de la cinta (por defecto: periodic):\n"
      "    periodic   - Frontera periodica (wrap-around)\n"
      "    reflective - Frontera reflectora (rebote de orientacion)\n"
      "    sliding    - Frontera deslizante (cinta de tamaño dinamico)\n\n";
    exit(EXIT_SUCCESS);
  }

  if (argc < 2 || argc > 3) {
    std::cout << "Modo de empleo: ./Langton ./test_files/<fichero> [periodic|reflective|sliding]\n"
              << "Pruebe './Langton --help' para mas informacion.\n";
    exit(EXIT_FAILURE);
  }
}

int main(int argc, char* argv[]) {
  Usage(argc, argv);

  std::string filename  = argv[1];
  std::string tape_type = (argc == 3) ? argv[2] : "periodic";

  try {
    Simulator simulation(filename, tape_type);
    simulation.Run();
  } catch (const Exception& e) {
    std::cerr << "Excepcion: " << e.what() << '\n';
    return 1;
  } catch (const std::exception& e) {
    std::cerr << "Error inesperado: " << e.what() << '\n';
    return 1;
  }
  return 0;
}