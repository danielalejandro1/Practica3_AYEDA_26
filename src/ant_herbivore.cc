// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_herbivore.cc: definiciones de la clase AntHerbivore
// Contiene las definiciones de la clase AntHerbivore
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "ant_herbivore.h"

/**
 * @brief Incrementa LifeTime con el valor numerico del color de la celda actual
 *       
 */
void AntHerbivore::GainLifeFromCell(const Tape& tape) {
    int color_val = static_cast<int>(tape.AccessCell(actual_coordx_, actual_coordy_));
    lifetime_ += color_val;
  }