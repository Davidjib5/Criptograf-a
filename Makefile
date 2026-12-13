# Compila la práctica y sus pruebas en WSL
# Si añadís otro .cpp, incluidlo también en FUENTES

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude

PROGRAMA = shamir
PRUEBAS = test_shamir

FUENTES = src/main.cpp src/shamir.cpp src/modular.cpp src/validaciones.cpp src/interfaz.cpp
FUENTES_PRUEBAS = tests/test_shamir.cpp src/shamir.cpp src/modular.cpp src/validaciones.cpp

.PHONY: all test clean

all: $(PROGRAMA)

$(PROGRAMA): $(FUENTES) include/shamir.h include/modular.h include/validaciones.h include/interfaz.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(FUENTES) -o $(PROGRAMA)

$(PRUEBAS): $(FUENTES_PRUEBAS) include/shamir.h include/modular.h include/validaciones.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(FUENTES_PRUEBAS) -o $(PRUEBAS)

test: $(PRUEBAS)
	./$(PRUEBAS)

clean:
	rm -f $(PROGRAMA) $(PRUEBAS)
