CFLAGS = -std=c99 -Wall -Wextra -pedantic
SDLFLAGS= $(shell sdl2-config --cflags --libs)
IMA=-lSDL2_image
all: structures affichage
structures: structures.o
	clang -o  structures structures.o
structures.o: structures.c structures.h
	clang -c $(CFLAGS) structures.c structures.h
run_struct:
	./structures
affichage: affichage.c
	clang affichage.c $(SDLFLAGS) $(IMA) -o affichage
fond: fond.c
	clang -o fond $(SDLFLAGS) fond.c 
run_fond:
	./fond
run_affichage:
	./affichage
clean:
	rm -f structures *.o  affichage fond
