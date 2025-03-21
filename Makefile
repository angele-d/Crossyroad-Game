CFLAGS = -std=c99 -Wall -Wextra -pedantic -fsanitize=address -g
FL = -fsanitize=address
SDLFLAGS= $(shell sdl2-config --cflags --libs)
IMA=-lSDL2_image
NCUR = -lncurses
CC = gcc

all: structures affichage

structures: structures.o
	$(CC) -o  structures $(FL) structures.o


affichage: affichage.c
	$(CC) affichage.c $(SDLFLAGS) $(IMA) $(FL) -o affichage
run_affichage:
	./affichage

terminal: terminal.c lanes.o structures.o
	$(CC) terminal.c $(NCUR) $(CFLAGS) -o terminal lanes.o structures.o
fond: fond.c
	$(CC) fond.c $(SDLFLAGS) -lSDL2 $(IMA) $(FL) -o fond
run_fond:
	./fond
lanes.o: lanes.c structures.h
	$(CC) -c $(CFLAGS) lanes.c
structures.o: structures.c structures.h
	$(CC) -c $(CFLAGS) structures.c structures.h
run_struct:
	./structures
run_terminal:
	./terminal

clean:
	rm -f structures affichage fond terminal  *.o *.h.gch
