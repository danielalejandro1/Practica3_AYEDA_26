// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo tape_sliding.h: declaraciones de la clase TapeSliding.
// Contiene las declaraciones de la clase TapeSliding
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef TAPE_SLIDING_H
#define TAPE_SLIDING_H

#include "tape.h"
#include "ant.h"
#include "slidingvector.h"

class TapeSliding : public Tape {
 public:
  TapeSliding(int size_x, int size_y, int num_colors)
      : Tape(size_x, size_y, num_colors) {}

  void HandleBoundary(Ant* ant) override;
};

#endif  // TAPE_SLIDING_H