// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_c_di.cc: definiciones de la clase Ant_C_DI
// Contiene las definiciones de la clase Ant_C_DI
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "ant_c_di.h"

/**
 * @brief Ejecuta un paso de la hormiga C-DI:
 *        Guarda la orientacion anterior, gira a la derecha si la celda es blanca
 *        o a la izquierda si es negra, incrementa el color de la celda
 *        y avanza en diagonal combinando la orientacion anterior y la nueva
 *
 * @param tape Referencia a la cinta sobre la que se mueve la hormiga
 */
void Ant_C_DI::AntMovement(Tape& tape) {
    Color cell = tape.AccessCell(actual_coordx_, actual_coordy_);
    Orientation old_orientation = orientation_;
    if (cell == Color::White) {
      TurnRight();
    }
    else {                     
      TurnLeft();
    }
    tape.IncrementCellColor(actual_coordx_, actual_coordy_);
    MoveDiagonal(old_orientation);
  }