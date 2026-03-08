// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo tape_reflective.h: declaraciones de la clase TapeReflective.
// Contiene las declaraciones de la clase TapeReflective
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef TAPE_REFLECTIVE_H
#define TAPE_REFLECTIVE_H

#include "tape.h"
#include "ant.h"

class TapeReflective : public Tape {
 public:
  TapeReflective(int size_x, int size_y, int num_colors)
      : Tape(size_x, size_y, num_colors) {}

  void HandleBoundary(Ant* ant) override;
};

#endif  // TAPE_REFLECTIVE_H