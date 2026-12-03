CXX      = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra
SRC      = src

all: pd

pd: $(SRC)/main.cpp $(SRC)/*.hpp
	$(CXX) $(CXXFLAGS) -o pd $(SRC)/main.cpp

pruebas: $(SRC)/pruebas.cpp $(SRC)/*.hpp
	$(CXX) -O1 -g -std=c++17 -fsanitize=address,undefined -o pruebas $(SRC)/pruebas.cpp
	./pruebas

bench: pd
	./pd bench resultados.csv

bench-rapido: pd
	./pd bench resultados.csv rapido

graficos:
	python3 graficos.py resultados.csv graficos

clean:
	rm -f pd pruebas resultados.csv
