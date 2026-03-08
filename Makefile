# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Asignatura: Algoritmos y Estructuras de Datos Avanzadas
# Curso: 2º
# Práctica 3
# Autor: Daniel Alejandro Goncalves Rodrigues
# Correo: alu0101595573@ull.edu.es
# Fecha: 09/03/2026
# Archivo Makefile: archivo que compila todos los ficheros
CXX      = g++
CXXFLAGS = -std=c++17 -g -Wall -I src
LDFLAGS  =

EXECUTABLE = Langton
SOURCES    = $(wildcard src/*.cc)
OBJECTS    = $(patsubst src/%.cc, bin/%.o, $(SOURCES))

all: bin $(EXECUTABLE)

# Crea la carpeta bin si no existe
bin:
	mkdir -p bin

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Compila cada .cc de src/ y deja el .o en bin/
bin/%.o: src/%.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: all clean
clean:
	rm -f $(EXECUTABLE)
	rm -rf bin
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;