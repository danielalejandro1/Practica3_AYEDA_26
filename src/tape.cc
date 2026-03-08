// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo tape.cc: definiciones de la clase Tape.
// Contiene las definiciones de la clase Tape
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés


#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "ant.h"
#include "exceptions.h"
#include "tape.h"

/**
 * @brief Namespace que contiene codigos ANSI para colorear la salida en terminal
 *
 * Este namespace define constantes con codigos ANSI que permiten
 * cambiar el color de fondo de la terminal al imprimir texto
 */
namespace AnsiColor {
  const std::string RESET = "\033[0m";
  const std::string WHITE = "\033[47m";      
  const std::string BLACK = "\033[40m";      
  const std::string RED = "\033[41m";        
  const std::string GREEN = "\033[42m";      
  const std::string BLUE = "\033[44m";       
  const std::string YELLOW = "\033[43m";     
  const std::string MAGENTA = "\033[45m";    
  const std::string CYAN = "\033[46m";
  
  const std::string& FromColor(Color color) {
    switch (color) {
      case Color::Black:
        return BLACK;
      case Color::Red:
        return RED;
      case Color::Green:   
        return GREEN;
      case Color::Blue:    
        return BLUE;
      case Color::Yellow:  
        return YELLOW;
      case Color::Magenta:  
        return MAGENTA;
      case Color::Cyan:    
        return CYAN;
      default: return WHITE;
    }
  }
}



/**
 * @brief Funcion que devuelve el color de una celda especifica
 *        0 = blanco, 1 = negro
 *
 * @param coord_x Fila de la celda
 * @param coord_y Columna de la celda
 * @return Cell El color de la celda
 */
Color Tape::AccessCell(int coord_x, int coord_y) const {
  return tape_[coord_x][coord_y];
}

/**
 * @brief Funcion que sirve para cambiar el color de una celda especifica
 *
 *
 * @param coord_x Fila de la celda
 * @param coord_y Columna de la celda
 * @param color El nuevo color a escribir (true = blanco/false = negro)
 */
void Tape::ModifyCell(int coord_x, int coord_y, Color color) {
  tape_[coord_x][coord_y] = color;
}

/**
 * @brief Incrementa el color de una celda al siguiente en el ciclo de colores
 *        disponibles, volviendo al color 0 al superar el maximo
 *
 * @param coord_x Fila de la celda a modificar
 * @param coord_y Columna de la celda a modificar
 */
void Tape::IncrementCellColor(int coord_x, int coord_y) {
  int next_color = (static_cast<int>(tape_[coord_x][coord_y]) + 1) % num_colors_; 
  tape_[coord_x][coord_y] = static_cast<Color>(next_color);
}


/**
 * @brief Registra un puntero a una hormiga en la cinta para poder
 *        representarla al imprimir
 *
 * @param ant Puntero a la hormiga que se va a registrar
 */
void Tape::AddAnt(const Ant* ant) {
  ants_.push_back(ant);
}


/**
 * @brief Sobrecarga del operador de inserccion, para poder imprimir en pantalla
 * la cinta Si la hormiga esta en una casilla la dibuja con su direccion Sino se
 * encuentra, dibuja una B (blanco) o  X (negro) en la celda actual
 *
 * @param os Flujo de salida
 * @param tape La cinta que se va a imprimir
 * @return std::ostream& flujo de salida
 */
std::ostream& operator<<(std::ostream& os, const Tape& tape) {
  int row_min = tape.GetRowMin();
  int row_max = tape.GetRowMax();
  int col_min = tape.GetColMin();
  int col_max = tape.GetColMax();

  // Cabecera: índices de columna (dígito menos significativo)
  os << "   ";  // un espacio extra para alinear índices de 2 dígitos
  for (int j = col_min; j <= col_max; ++j) {
    if (j < 0) {
      os << j;        // muestra -1, -2, etc.
    } 
    else {       
     os << j; // alinea los positivos
    }
  }
  os << "\n   ";
  for (int j = col_min; j <= col_max; ++j) {
    os << '-';
  }
  os << '\n';

  for (int i = row_min; i <= row_max; ++i) {
    // Índice de fila (dígito menos significativo)
    if (i < 0) {
      os << i << "|";   // -1|
    }
    else {        
      os << ' ' << i << "|";  //  0|
    }
    for (int j = col_min; j <= col_max; ++j) {
      // ¿Hay alguna hormiga viva en (i,j)?
      bool ant_found = false;
      for (const Ant* ant : tape.ants_) {
        if (ant && ant->IsAlive() &&
          ant->GetCoordX() == i && ant->GetCoordY() == j) {
          // Fondo de la celda + sprite de la hormiga
          Color cell_color = tape.tape_[i][j];
          os << AnsiColor::FromColor(cell_color)
             << static_cast<char>(ant->GetSprite())
             << AnsiColor::RESET;
          ant_found = true;
          break; // En condición de carrera solo se muestra la primera hormiga encontrada
        }
      }

      if (!ant_found) {
        // Solo el color de fondo, sin número
        Color cell_color = tape.tape_[i][j];
        os << AnsiColor::FromColor(cell_color) << ' ' << AnsiColor::RESET;
      }
    }
    os << "|\n";
  }
  return os;
}

/**
 * @brief Sobrecarga del operador de extraccion
 *        Lee posiciones de celdas negras desde un flujo de entrada
 *
 *
 * @param is Flujo de entrada
 * @param tape Cinta donde se guardaran los datos
 * @return std::istream& Flujo de entrada
 */
std::istream& operator>>(std::istream& is, Tape& tape) {
  // Leer posiciones negras
  int pos_i, pos_j, color_val;
  while (is >> pos_i >> pos_j >> color_val) {
    if (pos_i >= tape.GetRowMin() && pos_i <= tape.GetRowMax() &&
        pos_j >= tape.GetColMin() && pos_j <= tape.GetColMax() &&
        color_val >= 0 && color_val < tape.GetNumColors()) {
      tape.ModifyCell(pos_i, pos_j, static_cast<Color>(color_val));
    }
  }
  return is;
}


/**
 * @brief Escribe en el flujo de salida las celdas que no son blancas
 *        con el formato: fila columna color, una por linea
 *
 * @param os Flujo de salida donde se escribiran las celdas coloreadas
 */
void Tape::WriteColoredCells(std::ostream& os) const {
  for (int i = GetRowMin(); i <= GetRowMax(); ++i) {
    for (int j = GetColMin(); j <= GetColMax(); ++j) {
      int color_value = static_cast<int>(tape_[i][j]);
      if (color_value != 0) {  // No escribir celdas blancas
        os << i << " " << j << " " << color_value << std::endl;
      }
    }
  }
}