// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo tape_sliding.cc: definiciones de la clase TapeSliding.
// Contiene las definiciones de la clase TapeSliding
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "tape.h"
#include "ant.h"
#include "slidingvector.h"
#include "tape_sliding.h"

 /**
   * @brief Expande la cinta si la hormiga sale del rango actual
   *        Captura SVException para detectar en qué borde ocurre la salida
   *
   */
  void TapeSliding::HandleBoundary(Ant* ant) {
    int coord_x = ant->GetCoordX();
    int coord_y = ant->GetCoordY();

    // 1. Expandir filas si es necesario
    bool row_ok = false;
    while (!row_ok) {
      try {
        // Acceso de prueba (solo a la fila, no a la celda completa)
        (void)tape_[coord_x];
        row_ok = true;
      } catch (const SVException& exception) {
        // Crear nueva fila del mismo ancho que las existentes
        SlidingVector<Color> new_row(GetColMin(), GetColMax(), Color::White);
        if (exception.GetBorder() == SVBorder::MIN) {
          tape_.PushFront((new_row));
        } else {
          tape_.PushBack((new_row));
        }
      }
    }
    // 2. Expandir columnas
    bool col_ok = false;
    while (!col_ok) {
      try {
        (void)tape_[coord_x][coord_y];
        col_ok = true;
      } catch (const SVException& exception) {
        for (int i = tape_.GetIndexMin(); i <= tape_.GetIndexMax(); ++i) {
          if (exception.GetBorder() == SVBorder::MIN) {
            tape_[i].PushFront(Color::White);
          } else {
            tape_[i].PushBack(Color::White);
          }
        }
      }
    }
  }