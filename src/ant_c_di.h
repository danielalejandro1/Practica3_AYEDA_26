// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_c_di.h: declaraciones de la clase Ant_C_DI
// Contiene las declaraciones de la clase Ant_C_DI
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef ANT_C_DI_H
#define ANT_C_DI_H

#include "ant_carnivore.h"
#include "tape.h"

class Ant_C_DI : public AntCarnivore {
 public:
  // LifeTime inicial = 15, voracidad = 30 %
  Ant_C_DI() : AntCarnivore(15, 30) {}

  std::string GetType() const override { return "C-DI"; }
  int GetRequiredColors() const override { return 2; }

  void AntMovement(Tape& tape) override;
};

#endif  // ANT_C_DI_H
