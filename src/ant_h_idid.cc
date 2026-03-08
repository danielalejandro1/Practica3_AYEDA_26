// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_h_idid.cc: definiciones de la clase Ant_H_IDID
// Contiene las definiciones de la clase Ant_H_IDID
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "ant_h_idid.h"

/**
 * @brief Ejecuta un paso de la hormiga H-IDID:
 *        Gana vida segun el color de la celda actual,
 *        gira a la izquierda si el color es 0 o 2, a la derecha si es 1 o 3,
 *        incrementa el color de la celda y avanza una casilla al frente
 *
 * @param tape Referencia a la cinta sobre la que se mueve la hormiga
 */
void Ant_H_IDID::AntMovement(Tape& tape) {
    Color cell = tape.AccessCell(actual_coordx_, actual_coordy_);
    int color_val = static_cast<int>(cell);
    GainLifeFromCell(tape);
    if (color_val == 0 || color_val == 2) { // 0 y 2 = Izq
      TurnLeft();
    }
    else { // 1 y 3 = Der                
      TurnRight();
    }
    tape.IncrementCellColor(actual_coordx_, actual_coordy_);
    MoveForward();
  }