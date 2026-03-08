// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo sv_exceptions.h: declaraciones y definiciones de la clase SVException.
// Contiene las declaraciones y definiciones de la clase SVException
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés


#ifndef SV_EXCEPTION_H
#define SV_EXCEPTION_H

#include <exception>
#include <string>

#include "exceptions.h"

enum class SVBorder { MIN, MAX };

class SVException : public Exception {   
 public:
 
 /**
 *  @brief Excepcion cuando se intenta acceder a un indice fuera del
 *  rango permitido en SlidingVector
 */
  SVException(int index, int index_min, int index_max, SVBorder border)
      : Exception("SVException: indice " + std::to_string(index) +
                  " fuera del rango [" + std::to_string(index_min) +
                  ".." + std::to_string(index_max) + "] - borde " +
                  (border == SVBorder::MIN ? "MIN" : "MAX")),  
        border_(border) {}

  SVBorder GetBorder() const { return border_; } // para saber que borde poder aumentar

 private:
  SVBorder border_;
};

#endif // SV_EXCEPTION_H