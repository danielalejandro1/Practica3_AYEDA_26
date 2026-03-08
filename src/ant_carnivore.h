// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_carnivore.h: declaraciones de la clase AntCarnivore
// Contiene las declaraciones de la clase AntCarnivore
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef ANT_CARNIVORE_H
#define ANT_CARNIVORE_H

#include <algorithm>

#include "ant.h"
#include "tape.h"

class AntCarnivore : public Ant {
 public:
  AntCarnivore(int initial_lifetime, int voracity)
      : voracity_(voracity) {
    lifetime_ = initial_lifetime;
  }

  virtual ~AntCarnivore() = default;
  int GetVoracity() const { return voracity_; }
  std::string GetColorCode() const override { return "\033[41m\033[97m"; }
  void ConsumeAnt(Ant& prey, bool total);
  
 protected:
  int voracity_;  
  void MoveDiagonal(Orientation old_orientation);
};

#endif  // ANT_CARNIVORE_H
