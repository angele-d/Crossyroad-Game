CFLAGS = -std=c99 -Wall -Wextra -pedantic -fsanitize=address -g
FL = -fsanitize=address
SDLFLAGS= $(shell sdl2-config --cflags --libs)
IMA=-lSDL2_image
NCUR = -lncurses
CC = clang

all: 

structures: structures.o
	$(CC) $(FL) structures.o -lm -o structures
structures.o: structures.c structures.h
	$(CC) -c $(CFLAGS) structures.c structures.h
test_structures: structures.o test_structures.o
	$(CC) $(FL) structures.o test_structures.o -lm -o test_structures
test_structures.o: test_structures.c
	$(CC) -c $(CFLAGS) test_structures.c



affichage: affichage.c
	$(CC) affichage.c $(SDLFLAGS) $(IMA) $(FL) -o affichage


terminal: terminal.c structures.o lanes.o
	$(CC) terminal.c $(NCUR) $(FL) $(CFLAGS) structures.o lanes.o -lm -o terminal


fond: fond.c
	$(CC) fond.c $(SDLFLAGS) -lSDL2 $(IMA) $(FL) -o fond

menuSDL: menuSDL.c
	$(CC) $(CFLAGS) menuSDL.c $(SDLFLAGS) -lSDL2 $(IMA) $(FL) -o menuSDL

lanes: lanes.o structures.o
	$(CC) $(FL) lanes.o structures.o -lm -o lanes
lanes.o: lanes.c lanes.h
	$(CC) -c $(CFLAGS) lanes.c lanes.h
test_lanes: lanes.o test_lanes.o structures.o
	$(CC) $(FL) test_lanes.o lanes.o structures.o -lm -o test_lanes
test_lanes.o: test_lanes.c
	$(CC) -c $(CFLAGS) test_lanes.c


run_struct:
	./structures
run_affichage:
	./affichage
run_terminal:
	./terminal
run_fond:
	./fond
run_menuSDL:
	./menuSDL
run_lanes:
	./lanes

run_test_structures: test_structures
	./test_structures
run_test_lanes: test_lanes
	./test_lanes

clean:
	rm -f structures affichage fond menuSDL terminal test_structures test_lanes *.o *.h.pch *.h.gch
