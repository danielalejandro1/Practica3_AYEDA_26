// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo tape_reflective.cc: definiciones de la clase TapeReflective.
// Contiene las definiciones de la clase TapeReflective
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "tape_reflective.h"

  /**
   * @brief Si la hormiga sale del rango:
   *          1. Se fuerza a que regrese a su posicion anterior
   *          2. Invierte la orientacion 
   *  
   */
  void TapeReflective::HandleBoundary(Ant* ant) {
    int coord_x = ant->GetCoordX();
    int coord_y = ant->GetCoordY();

    int row_min = GetRowMin(), row_max = GetRowMax();
    int col_min = GetColMin(), col_max = GetColMax();

    bool out_x = (coord_x < row_min || coord_x > row_max);
    bool out_y = (coord_y < col_min || coord_y > col_max);

    if (!out_x && !out_y) {
      return;
    }

    Orientation current = ant->GetOrientation();
    Orientation new_ori = current;

    if (out_x) {
      coord_x = (coord_x < row_min) ? row_min : row_max;
      if (current == Up) {
        new_ori = Down;
      }
      else if (current == Down) {
        new_ori = Up;
      }
    }
    if (out_y) {
      coord_y = (coord_y < col_min) ? col_min : col_max;
      if (new_ori == Left) {        
        new_ori = Right;
      }
      else if (new_ori == Right) {  
        new_ori = Left;
      }
    }

    ant->SetCoords(coord_x, coord_y);
    ant->SetOrientation(new_ori);
  }