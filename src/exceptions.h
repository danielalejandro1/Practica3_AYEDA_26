// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo exceptions.h: declaraciones y definiciones de la clase Exceptions.
// Contiene las declaraciones y definiciones de la clase Exceptions
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class Exception : public std::exception {
 protected:
  std::string error_message_;

 public:
  explicit Exception(const std::string& error_message)
      : error_message_(error_message) {}
  const char* what() const noexcept override { return error_message_.c_str(); }
};

/**
 * @brief Error cuando no se puede abrir un fichero
 *
 */
class FileOpenException : public Exception {
 public:
  explicit FileOpenException(const std::string& filename)
      : Exception("Error: No se pudo abrir el fichero '" + filename + "'.") {}
};


/**
 * @brief Error cuando se recibe una orientacion desconocida
 *
 */
class InvalidOrientationException : public Exception {
 public:
  explicit InvalidOrientationException(int orientation)
      : Exception("Error: Orientacion invalida (" +
                  std::to_string(orientation) +
                  "). Debe ser Up, Down, Right o Left.") {}
};

/**
 * @brief Error cuando el numero de colores de la cinta no coincide
 *        con las reglas de la hormiga
 */
class ColorMismatchException : public Exception {
 public:
  ColorMismatchException(const std::string& ant_type, int ant_colors, int tape_colors)
      : Exception("Error: La hormiga tipo '" + ant_type + 
                  "' requiere " + std::to_string(ant_colors) + 
                  " colores, pero la cinta tiene " + std::to_string(tape_colors) + 
                  " colores.") {}
};

#endif  // EXCEPTIONS_H