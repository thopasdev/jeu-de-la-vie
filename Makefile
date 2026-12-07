#Réglages
CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Isrc
LDLIBS   = -lsfml-graphics -lsfml-window -lsfml-system

#Fichiers
SRC           = $(wildcard src/*.cpp src/*/*.cpp)
HEADERS       = $(wildcard src/*/*.h)
SRC_SANS_MAIN = $(filter-out src/main.cpp, $(SRC))
TESTS         = $(wildcard test/*.cpp)

#Cibles
all: main

main: $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o main $(LDLIBS)

#torique : le planeur traverse les bords
run: main
	./main grilles/planeur.txt graphique 200 torique

#bords = murs : le planeur s'arrete (stable au tour 29)
run-normal: main
	./main grilles/planeur.txt graphique 100

tests_bin: $(SRC_SANS_MAIN) $(TESTS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC_SANS_MAIN) $(TESTS) -o tests_bin $(LDLIBS)

test: tests_bin
	./tests_bin

clean:
	rm -f main tests_bin

.PHONY: all run run-normal test clean