// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_c_ddii.h: declaraciones de la clase Ant_H_DDII
// Contiene las declaraciones de la clase Ant_H_DDII
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef ANT_C_DDII_H
#define ANT_C_DDII_H

#include "ant_carnivore.h"
#include "tape.h"

class Ant_C_DDII : public AntCarnivore {
 public:
  Ant_C_DDII() : AntCarnivore(15, 50) {}

  std::string GetType() const override { return "C-DDII"; }
  int GetRequiredColors() const override { return 4; }

  void AntMovement(Tape& tape) override;
};

#endif  // ANT_C_DDII_H
