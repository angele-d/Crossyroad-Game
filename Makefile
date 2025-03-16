CFLAGS = -std=c99 -Wall -Wextra -pedantic -fsanitize=address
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
	$(CC) fond.c $(SDLFLAGS) -lSDL2 $(IMA) -o fond
run_fond:
	./fond

clean:
	rm -f structures *.o  affichage fond
