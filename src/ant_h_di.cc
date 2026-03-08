// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_h_di.cc: definiciones de la clase Ant_H_DI
// Contiene las definiciones de la clase Ant_H_DI
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "ant_h_di.h"

/**
 * @brief Ejecuta un paso de la hormiga H-DI
 *        Gana vida segun el color de la celda actual,
 *        gira a la derecha si la celda es blanca o a la izquierda si es negra,
 *        incrementa el color de la celda y avanza una casilla al frente
 *
 * @param tape Referencia a la cinta sobre la que se mueve la hormiga
 */
void Ant_H_DI::AntMovement(Tape& tape) {
    Color cell = tape.AccessCell(actual_coordx_, actual_coordy_);
    GainLifeFromCell(tape);
    if (cell == Color::White) {
      TurnRight();
    }
    else {                   
      TurnLeft();
    }
    tape.IncrementCellColor(actual_coordx_, actual_coordy_);
    MoveForward();
  }