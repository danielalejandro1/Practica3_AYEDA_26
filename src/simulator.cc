// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo simulator.cc: definiciones de la clase Simulator.
// Contiene las definiciones de la clase Simulator
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés


#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>

#include "ant.h"
#include "ant_h_di.h"
#include "ant_h_ddii.h"
#include "ant_h_idid.h"
#include "ant_c_di.h"
#include "ant_c_ddii.h"
#include "ant_c_idid.h"

#include "tape.h"
#include "tape_periodic.h"
#include "tape_reflective.h"
#include "tape_sliding.h"

#include "ant_carnivore.h"
#include "exceptions.h"
#include "simulator.h"

/**
 * @brief Destructor de la clase Simulator
 *        Libera la memoria dinamica de la cinta y de todas las hormigas
 */
Simulator::~Simulator() {
 delete tape_;
 for(Ant* ant : ants_) {
   delete ant;
 }
}

/**
 * @brief Instancia el tipo de cinta correcto segun el identificador
 *        recibido
 *
 * @param type    Cadena con el tipo de cinta ("periodic", "reflective", "sliding")
 * @param rows    Numero de filas de la cinta
 * @param cols    Numero de columnas de la cinta
 * @param num_colors Numero de colores que usara la cinta
 * @return Tape*  Puntero a la cinta creada
 */
Tape* Simulator::CreateTape(const std::string& type, int rows, int cols, int num_colors) {
  if (type == "reflective") {
    return new TapeReflective(rows, cols, num_colors);
  }
  else if (type == "sliding") {  
    return new TapeSliding   (rows, cols, num_colors);
  }
  else {                         
    return new TapePeriodic  (rows, cols, num_colors);
  }
}

/**
 * @brief Fabrica que instancia el tipo de hormiga correcto segun el identificador
 *        recibido. Lanza una excepcion si el tipo no es reconocido
 *
 * @param type Cadena con el tipo de hormiga a crear
 * @return Ant* Puntero a la hormiga creada
 */
Ant* Simulator::CreateAnt(const std::string& type) {
  if (type == "H-DI") {
    return new Ant_H_DI();
  } 
  else if (type == "H-DDII") {
    return new Ant_H_DDII();
  }
  else if (type == "H-IDID") {
    return new Ant_H_IDID();
  }
  else if (type == "C-DI") {
    return new Ant_C_DI();
  }
  else if (type == "C-DDII") {
    return new Ant_C_DDII();
  }
  else if (type == "C-IDID") {
    return new Ant_C_IDID();
  }
  else {
    throw Exception("Tipo de hormiga desconocido: " + type);
  }
}

/**
 * @brief Inicializa la simulacion cargando los datos desde un fichero
 *
 * @param file Nombre del fichero para hacer la simulacion
 */
Simulator::Simulator(const std::string& file, const std::string& tape_type) : tape_(nullptr), counter_(0), total_life_stolen_(0) {
  std::ifstream input_file(file);
  if (!input_file.is_open()) {
    throw FileOpenException(file);
  }

  int rows, cols, num_colors;
  input_file >> rows >> cols >> num_colors;
  
  try {
    tape_ = CreateTape(tape_type, rows, cols, num_colors);
    
    // Línea 2: hormigas
    input_file.ignore();
    std::string ants_line;
    std::getline(input_file, ants_line);
    
    std::istringstream ants_stream(ants_line);
    std::string ant_data;
    
    while (std::getline(ants_stream, ant_data, ';')) {
      size_t start = ant_data.find_first_not_of(" \t");
      if (start == std::string::npos) {
        continue;
      }
      ant_data = ant_data.substr(start);

      std::istringstream ant_stream(ant_data);
      std::string type;
      int coord_x, coord_y;
      char orientation_char;
      
      ant_stream >> type >> coord_x >> coord_y >> orientation_char;
      
      if (type.empty()) {
        continue;
      }

      Ant* ant = CreateAnt(type);
      
      int ant_required_colors = ant->GetRequiredColors();  
      if (ant_required_colors != num_colors) {
        delete ant; 
        throw ColorMismatchException(type, ant_required_colors, num_colors);
      }
      
      ant->SetCoords(coord_x, coord_y);
      
      Orientation orientation;
      switch (orientation_char) {
        case '^': 
          orientation = Up; 
        break;
        case 'v': 
          orientation = Down; 
        break;
        case '<': 
          orientation = Left; 
        break;
        case '>': 
          orientation = Right; 
        break;
        default: orientation = Up;
      }
      ant->SetOrientation(orientation);      
      ants_.push_back(ant);
      tape_->AddAnt(ant);
    }

    // Línea 3+: celdas coloreadas
    input_file >> *tape_;
    input_file.close();
    
  } catch (...) {
    if (tape_ != nullptr) {
      delete tape_;
      tape_ = nullptr;
    }
    for (Ant* ant : ants_) {
      delete ant;
    }
    ants_.clear();
    throw; 
  }
}

/**
 * @brief Imprime el estado actual de la simulacion:
 *        numero de paso, estado de la cinta (tape) y para cada hormiga
 *        su tipo, posicion actual y tiempo de vida restante.
 */
void Simulator::PrintState() const {
  std::cout << "Paso: " << counter_ << '\n';
  std::cout << *tape_;

  // Línea de info: H-DDII: (3,3) 10   C-IDID: (5,7) 15
  for (const Ant* ant : ants_) {
    std::cout << ant->GetType()
              << ": (" << ant->GetCoordX() << ',' << ant->GetCoordY() << ") "
              << ant->GetLifeTime() << "   ";
  }
  std::cout << '\n';
  std::cout << "vida total robada: " << total_life_stolen_ << '\n'; 

}

/**
 * @brief Aplica las reglas de interaccion entre hormigas que coinciden
 *        en la misma celda tras el movimiento:
 *        - Carnivora vs Herbivora: la carnivora se come totalmente a la herbivora
 *        - Carnivora vs Carnivora: la mas voraz se come totalmente a la menos voraz
 *        - Igual voracidad: se comen parcialmente entre si segun su voracidad
 */
void Simulator::ApplyInteractions() {
  size_t n = ants_.size();

  for (size_t i = 0; i < n; ++i) {
    if (!ants_[i]->IsAlive()) continue;
    AntCarnivore* predator = dynamic_cast<AntCarnivore*>(ants_[i]);
    if (!predator) {
      continue;
    }

    for (size_t j = 0; j < n; ++j) {
      if (i == j) {
        continue;
      }
      if (!ants_[j]->IsAlive()) {
        continue;
      }
      if (ants_[j]->GetCoordX() != predator->GetCoordX()) {
        continue;
      }
      if (ants_[j]->GetCoordY() != predator->GetCoordY()) { 
        continue;
      }
      AntCarnivore* other_carn = dynamic_cast<AntCarnivore*>(ants_[j]);

      if (!other_carn) {  // Carnivora se come totalmente a la herbivora
        int stolen = ants_[j]->GetLifeTime(); 
        predator->ConsumeAnt(*ants_[j], true);
        total_life_stolen_ += stolen;
      } 
      else if (i < j) { 
        if (predator->GetVoracity() > other_carn->GetVoracity()) {  // La mas voraz se come totalmente a la menos voraz
          int stolen = ants_[j]->GetLifeTime(); 
          predator->ConsumeAnt(*other_carn, true);
          total_life_stolen_ += stolen;
        } 
        else if (other_carn->GetVoracity() > predator->GetVoracity()) {
          int stolen = predator->GetLifeTime();
          other_carn->ConsumeAnt(*predator, true);
          total_life_stolen_ += stolen;
        } 
        else { // Misma voracidad: se comen parcialmente entre si
          int stolen = std::max(1, (other_carn->GetLifeTime() * predator->GetVoracity()) / 100);
          predator->ConsumeAnt(*other_carn, false);
          total_life_stolen_ += stolen;
        }
      }
    }
  }
}

/**
 * @brief Elimina del vector de hormigas aquellas cuyo LifeTime ha llegado a 0
 *        y sincroniza la lista de la cinta
 */
void Simulator::RemoveDeadAnts() {
  std::vector<Ant*> alive;
  for (Ant* ant : ants_) {
    if (ant->IsAlive()) {
      alive.push_back(ant);
    } 
    else {
      delete ant;
    }
  }
  ants_ = alive;

  // Sincronizar la lista de hormigas en la cinta para evitar punteros colgantes
  std::vector<const Ant*> alive_const(alive.begin(), alive.end());
  tape_->RefreshAnts(alive_const); 
}

/**
 * @brief Ejecuta el bucle principal de la simulacion
 *        El cual es controlado por el usuario cada paso ya sea
 *        Que quiera seguir con la simulacion, terminar o guardar el estado
 *        actual
 */
void Simulator::Run() {
  std::string user_input;

  while (!ants_.empty()) {
    std::cout << "\033[2J\033[1;1H";
    PrintState();

    std::cout << "\nENTER = siguiente paso  |  'q' = salir: ";
    std::getline(std::cin, user_input);

    if (!user_input.empty() && (user_input[0] == 'q' || user_input[0] == 'Q')) {
      break;
    }

    try {
      Update();
    } catch (const std::exception& exception) {
      std::cout << "Error: " << exception.what() << "\nSimulación detenida.\n";
      break;
    }
  }

  if (ants_.empty()) {
    std::cout << "\033[2J\033[1;1H";
    PrintState();
    std::cout << "\nTodas las hormigas han muerto.\n";
  }

  char save;
  std::cout << "\n¿Desea guardar el estado? (s/n): ";
  std::cin >> save;
  if (save == 's' || save == 'S') {
    try { 
      SaveState(); 
    }
    catch (const Exception& exception) { 
      std::cerr << exception.what() << '\n'; 
    }
  }
}

/**
 * @brief Guarda el estado actual de la simulacion en un fichero
 *
 */
void Simulator::SaveState() {
  std::string filename;
  std::cout << "Nombre del fichero de salida: ";
  std::cin >> filename;

  std::ofstream out(filename);
  if (!out.is_open()) {
    throw FileOpenException(filename);
  }
  out << tape_->GetActualSizeX() << ' ' << tape_->GetActualSizeY()
      << ' ' << tape_->GetNumColors() << '\n';

  for (size_t i = 0; i < ants_.size(); ++i) {
    out << ants_[i]->GetType()   << ' '
        << ants_[i]->GetCoordX() << ' '
        << ants_[i]->GetCoordY() << ' '
        << static_cast<char>(ants_[i]->GetSprite());
    if (i + 1 < ants_.size()) {
      out << " ; ";
    }
  }
  out << '\n';

  tape_->WriteColoredCells(out);
  out.close();
  std::cout << "Estado guardado en '" << filename << "'.\n";
}

/**
 * @brief Funcion que hace que la hormiga se mueva una vez
 *
 */
void Simulator::Update() {
  // 1. Cada hormiga viva se mueve
  for (Ant* ant : ants_) {
    if (!ant->IsAlive()) {
      continue;
    }
    ant->AntMovement(*tape_);
    tape_->HandleBoundary(ant);
  }

  // 2. Decrementar LifeTime (cada paso cuesta 1)
  for (Ant* ant : ants_) {
    if (ant->IsAlive()) {
      ant->DecrementLifeTime();
    }
  }

  // 3. Interacciones entre hormigas en la misma celda
  ApplyInteractions();
  // 4. Eliminar hormigas muertas
  RemoveDeadAnts();
  counter_++;
}