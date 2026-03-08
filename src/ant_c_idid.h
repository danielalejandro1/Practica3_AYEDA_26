// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_c_idid.h: declaraciones de la clase Ant_C_IDID
// Contiene las declaraciones de la clase Ant_C_IDID
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef ANT_C_IDID_H
#define ANT_C_IDID_H

#include "ant_carnivore.h"
#include "tape.h"

class Ant_C_IDID : public AntCarnivore {
 public:
  Ant_C_IDID() : AntCarnivore(15, 70) {}

  std::string GetType() const override { return "C-IDID"; }
  int GetRequiredColors() const override { return 4; }

  void AntMovement(Tape& tape) override;
};

#endif  // ANT_C_IDID_H
