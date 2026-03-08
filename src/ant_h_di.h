// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_h_di.h: declaraciones de la clase Ant_H_DI
// Contiene las declaraciones de la clase Ant_H_DI
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef ANT_H_DI_H
#define ANT_H_DI_H

#include "ant_herbivore.h"
#include "tape.h"

class Ant_H_DI : public AntHerbivore {
 public:
  Ant_H_DI() : AntHerbivore(10) {}

  std::string GetType() const override { return "H-DI"; }
  int GetRequiredColors() const override { return 2; }

  void AntMovement(Tape& tape) override;
};

#endif  // ANT_H_DI_H
