CFLAGS = -std=c99 -Wall -Wextra -pedantic
SDLFLAGS= $(shell sdl2-config --cflags --libs)
IMA=-lSDL2_image
CC = gcc

all: structures affichage

structures: structures.o
	$(CC) -o  structures structures.o
structures.o: structures.c structures.h
	$(CC) -c $(CFLAGS) structures.c structures.h
run_struct:
	./structures

affichage: affichage.c
	$(CC) affichage.c $(SDLFLAGS) $(IMA) -o affichage
run_affichage:
	./affichage

fond: fond.c
	$(CC) -o fond $(SDLFLAGS) fond.c 
run_fond:
	./fond

clean:
	rm -f structures *.o  affichage fond
