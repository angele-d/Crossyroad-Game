CFLAGS = -std=c99 -Wall -Wextra -pedantic -g
FL = -fsanitize=address
SDLFLAGS = $(shell sdl2-config --cflags --libs)
IMA = -lSDL2_image
MUS = -lSDL2_mixer
NCUR = -lncurses
CC = clang

all: 

test: test_structures test_lanes test_IA test_jeuSDL
run_test: run_test_structures run_test_lanes run_test_IA run_test_jeuSDL

structures: structures.o
	$(CC) $(FL) structures.o -lm -o structures
structures.o: structures.c structures.h
	$(CC) -c $(CFLAGS) structures.c structures.h
test_structures: structures.o test_structures.o
	$(CC) $(FL) structures.o test_structures.o -lm -o test_structures
test_structures.o: Test/test_structures.c
	$(CC) -c $(CFLAGS) Test/test_structures.c



affichage: affichage.c
	$(CC) affichage.c $(SDLFLAGS) $(IMA) $(FL) $(CFLAGS) -o affichage


terminal: terminal.c structures.o lanes.o
	$(CC) terminal.c $(NCUR) $(FL) $(CFLAGS) structures.o lanes.o -lm -o terminal


jeu: jeu.c poulet.o menuSDL.o option.o lanes.o jeuSDL.o structures.o IA.o dijkstra.o
	$(CC) jeu.c poulet.o menuSDL.o option.o lanes.o jeuSDL.o structures.o IA.o dijkstra.o $(SDLFLAGS) -lSDL2 $(IMA) $(FL) $(MUS) -o jeu

test_menuSDL: menuSDL.o test_menuSDL.o option.o
	$(CC) menuSDL.o test_menuSDL.o option.o $(SDLFLAGS) -lSDL2 $(IMA) $(FL) $(MUS) -o test_menuSDL
menuSDL.o:menuSDL.c option.h menuSDL.h
	$(CC) -c $(CFLAGS) menuSDL.c option.h menuSDL.h
option.o: option.c
	$(CC) -c $(CFLAGS) option.c
test_menuSDL.o: Test/test_menuSDL.c
	$(CC) -c $(CFLAGS) Test/test_menuSDL.c

lanes: lanes.o structures.o
	$(CC) $(FL) lanes.o structures.o -lm -o lanes
lanes.o: lanes.c lanes.h
	$(CC) -c $(CFLAGS) lanes.c lanes.h
test_lanes: lanes.o test_lanes.o structures.o
	$(CC) $(FL) test_lanes.o lanes.o structures.o -lm -o test_lanes
test_lanes.o: Test/test_lanes.c
	$(CC) -c $(CFLAGS) Test/test_lanes.c

jeuSDL : jeuSDL.o lanes.o structures.o
	$(CC) $(FL) jeuSDL.o lanes.o structures.o -lm -o jeuSDL
jeuSDL.o : jeuSDL.c jeuSDL.h
	$(CC) -c $(CFLAGS) jeuSDL.c jeuSDL.h

test_IA: IA.o test_IA.o lanes.o structures.o dijkstra.o poulet.o
	$(CC) $(FL) test_IA.o lanes.o IA.o structures.o dijkstra.o poulet.o -lm -o test_IA
test_IA.o: Test/test_IA.c
	$(CC) -c $(CFLAGS) Test/test_IA.c
IA.o: IA.c IA.h dijkstra.h poulet.h
	$(CC) -c $(CFLAGS) IA.c IA.h
dijkstra.o: dijkstra.h
	$(CC) -c $(CFLAGS) dijkstra.c dijkstra.h

test_jeuSDL: jeuSDL.o test_jeuSDL.o lanes.o structures.o
	$(CC) $(FL) $(IMA) $(CFLAGS) $(SDLFLAGS) test_jeuSDL.o lanes.o jeuSDL.o structures.o -lm -o test_jeuSDL
test_jeuSDL.o: Test/test_jeuSDL.c
	$(CC) -c $(CFLAGS)  Test/test_jeuSDL.c

test_poulet: poulet.o test_poulet.o lanes.o structures.o
	$(CC) $(FL) test_poulet.o lanes.o poulet.o structures.o -lm -o test_poulet
test_poulet.o: Test/test_poulet.c
	$(CC) -c $(CFLAGS) Test/test_poulet.c
poulet.o : poulet.h
	$(CC) -c $(CFLAGS) poulet.c poulet.h

run_struct:
	./structures
run_affichage:
	./affichage
run_terminal:
	./terminal
run_jeu:
	./jeu

run_lanes:
	./lanes

run_test_structures: test_structures
	./test_structures
run_test_lanes: test_lanes
	./test_lanes
run_test_IA: test_IA
	./test_IA
run_test_jeuSDL: test_jeuSDL
	./test_jeuSDL
run_test_menuSDL: test_menuSDL
	./test_menuSDL
run_test_poulet: test_poulet
	./test_poulet

clean:
	rm -f structures test_IA affichage jeu menuSDL test_menuSDL terminal test_structures test_lanes IA jeuSDL *.o *.h.pch *.h.gch test_jeuSDL
