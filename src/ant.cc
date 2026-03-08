// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant.cc: definiciones de la clase padre Ant.
// Contiene las definiciones de la clase Ant
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include <iostream>

#include "exceptions.h"
#include "ant.h"


/**
 * @brief Funcion que sirve para cambiar la dirección hacia donde mira la
 * hormiga. Utiliza un enum con simbolos  '^','<','v','>' para representar su
 * orientacion
 *
 * @param orientation La nueva orientacion
 */
void Ant::SetOrientation(Orientation orientation) {
  orientation_ = orientation;
  switch (orientation_) {
    case Left:
      current_sprite_ = OP_LEFT;
      break;
    case Right:
      current_sprite_ = OP_RIGHT;
      break;
    case Up:
      current_sprite_ = OP_UP;
      break;
    case Down:
      current_sprite_ = OP_DOWN;
      break;
  }
}

/**
 * @brief Gira la orientacion de la hormiga 90 grados hacia la izquierda
 *        Sigue el ciclo: Up -> Left -> Down -> Right -> Up
 */
void Ant::TurnLeft() {
  switch (orientation_) {
    case Up:    
      SetOrientation(Left); 
    break;
    case Left:  
      SetOrientation(Down); 
    break;
    case Down:  
      SetOrientation(Right); 
    break;
    case Right: 
      SetOrientation(Up); 
    break;
  }
}

/**
 * @brief Gira la orientacion de la hormiga 90 grados hacia la derecha
 *        Sigue el ciclo: Up -> Right -> Down -> Left -> Up
 */
void Ant::TurnRight() {
  switch (orientation_) {
    case Up:    
      SetOrientation(Right); 
    break;
    case Right: 
      SetOrientation(Down); 
    break;
    case Down:  
      SetOrientation(Left); 
    break;
    case Left:  
      SetOrientation(Up); 
    break;
  }
}

/**
 * @brief Desplaza la hormiga una celda en la direccion hacia la que esta mirando
 *        Up decrementa la fila, Down la incrementa, Left decrementa la columna
 *        y Right la incrementa
 */
void Ant::MoveForward() {
  switch (orientation_) {
    case Up:    
      actual_coordx_--; 
    break;
    case Down:  
      actual_coordx_++; 
    break;
    case Left:  
      actual_coordy_--; 
    break;
    case Right: 
      actual_coordy_++; 
    break;
  }
}


/**
 * @brief Sobrecarga del operador de insercion para imprimir la hormiga
 */
std::ostream& operator<<(std::ostream& os, const Ant& ant) {
  os << (char)ant.current_sprite_;
  return os;
}
