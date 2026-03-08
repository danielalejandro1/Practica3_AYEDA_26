// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo tape_periodic.cc: definiciones de la clase TapePeriodic.
// Contiene las definiciones de la clase TapePeriodic
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "tape_periodic.h"

  /**
   * @brief Envuelve las coordenadas de la hormiga dentro del rango actual
   *        Usa modulo con correccion para valores negativos
   */
  void TapePeriodic::HandleBoundary(Ant* ant) {
    int x = ant->GetCoordX();
    int y = ant->GetCoordY();

    int row_min = GetRowMin(), row_max = GetRowMax();
    int col_min = GetColMin(), col_max = GetColMax();
    int rows = row_max - row_min + 1;
    int cols = col_max - col_min + 1;

    x = row_min + ((x - row_min) % rows + rows) % rows;
    y = col_min + ((y - col_min) % cols + cols) % cols;

    ant->SetCoords(x, y);
  }