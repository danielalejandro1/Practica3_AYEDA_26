// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo tape.h: declaraciones de la clase Tape.
// Contiene las declaraciones de la clase Tape
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef TAPE_H
#define TAPE_H

#include <fstream>
#include <vector>

#include "slidingvector.h"

enum class Color : int {
  White = 0,
  Black = 1,
  Red = 2,
  Green = 3,
  Blue = 4,
  Yellow = 5,
  Magenta = 6,
  Cyan = 7
};

class Ant;  // forward declaration

class Tape {
 public:
  Tape(int size_x, int size_y, int num_colors) : 
    size_x_(size_x),
    size_y_(size_y),
    num_colors_(num_colors),
    tape_(0, size_x - 1, SlidingVector<Color>(0, size_y - 1, Color::White)) {}

  virtual ~Tape() = default;
  virtual void HandleBoundary(Ant* ant) = 0;

  Color AccessCell(int coord_x, int coord_y) const;
  void ModifyCell(int coord_x, int coord_y, Color color);
  void IncrementCellColor(int coord_x, int coord_y);

  friend std::istream& operator>>(std::istream& is, Tape& tape);
  friend std::ostream& operator<<(std::ostream& os, const Tape& tape);

  int GetSizeX() const { return size_x_; }
  int GetSizeY() const { return size_y_; }
  int GetActualSizeX() const { return GetRowMax() - GetRowMin() + 1; }
  int GetActualSizeY() const { return GetColMax() - GetColMin() + 1; }
  int GetNumColors() const { return num_colors_; }

  int GetRowMin() const { return tape_.GetIndexMin(); }
  int GetRowMax() const { return tape_.GetIndexMax(); }
  int GetColMin() const { return tape_[tape_.GetIndexMin()].GetIndexMin(); }
  int GetColMax() const { return tape_[tape_.GetIndexMin()].GetIndexMax(); }

  void WriteColoredCells(std::ostream& os) const;
  
  void AddAnt(const Ant* ant);
  void ClearAnts() { ants_.clear(); }
  void RefreshAnts(const std::vector<const Ant*>& ants) { ants_ = ants; }
  const std::vector<const Ant*>& GetAnts() const { return ants_; }

 protected:
  int size_x_;
  int size_y_;
  int num_colors_;
  SlidingVector<SlidingVector<Color>> tape_;
  std::vector<const Ant*> ants_;
};

#endif  // TAPE_H