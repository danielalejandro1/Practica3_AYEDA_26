// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_c_ddii.cc: definiciones de la clase Ant_H_DDII
// Contiene las definiciones de la clase Ant_H_DDII
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "ant_c_ddii.h"

/**
 * @brief Ejecuta un paso de la hormiga C-DDII:
 *        Guarda la orientacion anterior, gira a la derecha si el color es 0 o 1,
 *        a la izquierda si es 2 o 3, incrementa el color de la celda
 *        y avanza en diagonal combinando la orientacion anterior y la nueva
 *
 * @param tape Referencia a la cinta sobre la que se mueve la hormiga
 */
void Ant_C_DDII::AntMovement(Tape& tape) {
    Color cell = tape.AccessCell(actual_coordx_, actual_coordy_);
    int color_val = static_cast<int>(cell);
    Orientation old_orientation = orientation_;
    if (color_val == 0 || color_val == 1) {
      TurnRight();
    }
    else {                                   
      TurnLeft();
    }
    tape.IncrementCellColor(actual_coordx_, actual_coordy_);
    MoveDiagonal(old_orientation);
  }