// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo simulator.h: declaraciones de la clase Simulator.
// Contiene las declaraciones de la clase Simulator
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <string>
#include <vector>

// forward declarations
class Tape;
class Ant;

class Simulator {
 public:
  Simulator(const std::string& file, const std::string& tape_type = "periodic");
  ~Simulator();

  void Run();

 private:
  Tape* tape_;
  std::vector<Ant*> ants_;
  int counter_;
  int total_life_stolen_;

  void Update();
  void SaveState();
  void PrintState() const;
  void ApplyInteractions();
  void RemoveDeadAnts();

  Ant* CreateAnt(const std::string& type);
  Tape* CreateTape(const std::string& tape_type, int rows, int cols, int num_colors);
};

#endif  // SIMULATOR_H