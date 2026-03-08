// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant.cc: declaraciones de la clase padre Ant.
// Contiene las declaraciones de la clase Ant
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef ANT_H
#define ANT_H

enum Orientation { Left = 0, Right = 1, Up = 2, Down = 3 };

enum Sprite { OP_UP = '^', OP_LEFT = '<', OP_DOWN = 'v', OP_RIGHT = '>' };

#include <string>
#include <iostream>

#include "tape.h"

class Tape;
enum class Color : int;

class Ant {
 public:
  Ant(): 
    actual_coordx_(0),
    actual_coordy_(0),
    lifetime_(1),
    orientation_(Up),
    current_sprite_(OP_UP) {}

  virtual ~Ant() = default;
  virtual void AntMovement(Tape& tape) = 0;
  virtual std::string GetType() const = 0;
  virtual std::string GetColorCode() const = 0;
  virtual int GetRequiredColors() const = 0;

  Orientation GetOrientation() const { return orientation_; }
  void SetOrientation(Orientation orientation);

  void SetCoords(int coord_x, int coord_y) {
    actual_coordx_ = coord_x;
    actual_coordy_ = coord_y;
  }

  int GetCoordX() const { return actual_coordx_; }
  int GetCoordY() const { return actual_coordy_; }
  Sprite GetSprite() const { return current_sprite_; }

  int  GetLifeTime() const         { return lifetime_; }
  void SetLifeTime(int lifetime)   { lifetime_ = lifetime; }
  void DecrementLifeTime()         { if (lifetime_ > 0) lifetime_--; }
  bool IsAlive() const             { return lifetime_ > 0; }

  friend std::ostream& operator<<(std::ostream& os, const Ant& ant);

 protected:
  int actual_coordx_;
  int actual_coordy_;
  int lifetime_;
  Orientation orientation_;
  Sprite current_sprite_;

  void TurnLeft();
  void TurnRight();
  void MoveForward();
};

#endif  // ANT_H