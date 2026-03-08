// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_herbivore.h: declaraciones de la clase AntHerbivore
// Contiene las declaraciones de la clase AntHerbivore
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés


#ifndef ANT_HERBIVORE_H
#define ANT_HERBIVORE_H

#include "ant.h"
#include "tape.h"

class AntHerbivore : public Ant {
 public:
  explicit AntHerbivore(int initial_lifetime) {
    lifetime_ = initial_lifetime;
  }
  virtual ~AntHerbivore() = default;

  std::string GetColorCode() const override { return "\033[42m\033[30m"; }

 protected:
  void GainLifeFromCell(const Tape& tape);
};

#endif  // ANT_HERBIVORE_H
