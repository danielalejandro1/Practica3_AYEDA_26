// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo ant_carnivore.cc: definiciones de la clase AntCarnivore
// Contiene las definiciones de la clase AntCarnivore
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés

#include "ant_carnivore.h"

/**
 * @brief La hormiga carnivora consume el tiempo de vida de otra hormiga.
 *        Si total es true, absorbe todo el LifeTime de la presa y la mata.
 *        Si total es false, roba un porcentaje segun su voracidad.
 *
 * @param prey  Referencia a la hormiga que es consumida
 * @param total Si es true la consume totalmente, si es false parcialmente
 */
void AntCarnivore::ConsumeAnt(Ant& prey, bool total = false) {
  if (total) {
    lifetime_ += prey.GetLifeTime();  // Se come totalmente a la herbivora
    prey.SetLifeTime(0);
  } 
  else {
    int stolen = std::max(1, (prey.GetLifeTime() * voracity_) / 100);  // Roba un porcentaje a otra carnivora
    prey.SetLifeTime(prey.GetLifeTime() - stolen);
    lifetime_ += stolen;
  }
}


/**
 * @brief Desplaza la hormiga en diagonal combinando la orientacion anterior
 *        y la nueva tras el giro. La componente vertical la aporta la orientacion
 *        que sea vertical (Up/Down) y la horizontal la que sea horizontal (Left/Right),
 *        independientemente de si son la anterior o la nueva
 *
 * @param old_orientation Orientacion de la hormiga antes de realizar el giro
 */
void AntCarnivore::MoveDiagonal(Orientation old_orientation) {
  int coord_x = 0, coord_y = 0;

  // Componente vertical
  if (old_orientation == Up) { 
    coord_x = -1;
  }
  else if (old_orientation == Down) {
    coord_x =  1;
  }
  else if (orientation_ == Up) {   
    coord_x = -1;
  }
  else if (orientation_ == Down) {    
    coord_x =  1;
  }
  // Componente horizontal
  if (old_orientation == Left) {  
    coord_y = -1;
  }
  else if (old_orientation == Right) { 
    coord_y =  1;
  }
  else if (orientation_ == Left) {  
    coord_y = -1;
  }
  else if (orientation_ == Right) {    
    coord_y =  1;
  }
  actual_coordx_ += coord_x;
  actual_coordy_ += coord_y;
}