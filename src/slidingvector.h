// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Algoritmos y Estructuras de Datos Avanzadas
// Curso: 2º
// Práctica 3
// Autor: Daniel Alejandro Goncalves Rodrigues
// Correo: alu0101595573@ull.edu.es
// Fecha: 09/03/2026
// Archivo slidingvector.h: declaraciones y definiciones de la clase SlidingVector.
// Contiene las declaraciones y definiciones de la clase SlidingVector
// para darle funcionalidad a la misma.
// Referencias:
// Enlaces de interés


#ifndef SLIDING_VECTOR_H
#define SLIDING_VECTOR_H

#include <vector>
#include <utility>

#include "sv_exceptions.h"

template<class T>
class SlidingVector {
 public:
  SlidingVector() : index_min_(0), index_max_(-1) {}
  // index_max_ < index_min_ indica vector vacío. No iterar sobre él.

  SlidingVector(int index_min, int index_max, const T& value = T{}) :
    index_min_(index_min),
    index_max_(index_max),
    data_(index_max - index_min + 1, value) {}

  int GetIndexMin() const { return index_min_; }
  int GetIndexMax() const { return index_max_; }
  int GetSize() const { return static_cast<int>(data_.size()); }


  /**
  * @brief Accede al elemento en la posicion indicada
  * @param index indice del elemento
  * @return Referencia al elemento almacenado
  */
  T& operator[](int index) {
    if (index < index_min_)
      throw SVException(index, index_min_, index_max_, SVBorder::MIN);
    if (index > index_max_)
      throw SVException(index, index_min_, index_max_, SVBorder::MAX);
    return data_[index - index_min_];
  }

  /**
   * @brief Accede al elemento en la posicion indicada (constante)
   * @param index indice del elemento
   * @return Referencia al elemento almacenado
   */
  const T& operator[](int index) const {
    if (index < index_min_)
      throw SVException(index, index_min_, index_max_, SVBorder::MIN);
    if (index > index_max_)
      throw SVException(index, index_min_, index_max_, SVBorder::MAX);
    return data_[index - index_min_];
  }
  
  /**
   * @brief Añade un elemento al final del SlidingVector
   * @param value Valor que se inserta
   */
   void PushBack(const T& value) {
    data_.push_back(value);
    index_max_++;
  }

  /**
   * @brief Añade un elemento al principio del SlidingVector
   * @param value Valor que se inserta
   */
  void PushFront(const T& value) {
    data_.insert(data_.begin(), value);
    index_min_--;
  }

 private:
  int index_min_;
  int index_max_;
  std::vector<T> data_;
};

#endif // SLIDING_VECTOR_H