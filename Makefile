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

structures_FLAGS.o: structures.c structures.h
	$(CC) -c $(CFLAGS) structures.c structures.h
test_structures: structures_FLAGS.o test_structures.o
	$(CC) $(FL) structures.o test_structures.o -lm -o test_structures
test_structures.o: Test/test_structures.c
	$(CC) -c $(CFLAGS) Test/test_structures.c




terminal_FLAGS: terminal.c structures_FLAGS.o lanes_FLAGS.o
	$(CC) terminal.c $(NCUR) $(FL) $(CFLAGS) structures_FLAGS.o lanes_FLAGS.o -lm -o terminal


jeu_FLAGS: jeu.c poulet_FLAGS.o menuSDL_FLAGS.o option_FLAGS.o lanes_FLAGS.o jeuSDL_FLAGS.o structures_FLAGS.o IA_FLAGS.o dijkstra_FLAGS.o
	$(CC) jeu.c poulet_FLAGS.o menuSDL_FLAGS.o option_FLAGS.o lanes_FLAGS.o jeuSDL_FLAGS.o structures_FLAGS.o IA_FLAGS.o dijkstra_FLAGS.o $(SDLFLAGS) -lSDL2 $(IMA) $(FL) $(MUS) -o jeu

test_menuSDL: menuSDL_FLAGS.o test_menuSDL.o option_FLAGS.o
	$(CC) menuSDL.o test_menuSDL.o option.o $(SDLFLAGS) -lSDL2 $(IMA) $(FL) $(MUS) -o test_menuSDL
menuSDL_FLAGS.o:menuSDL.c option.h menuSDL.h
	$(CC) -c $(CFLAGS) menuSDL.c option.h menuSDL.h
option_FLAGS.o: option.c
	$(CC) -c $(CFLAGS) option.c
test_menuSDL.o: Test/test_menuSDL.c
	$(CC) -c $(CFLAGS) Test/test_menuSDL.c

lanes_FLAGS.o: lanes.c lanes.h
	$(CC) -c $(CFLAGS) lanes.c lanes.h
test_lanes: lanes_FLAGS.o test_lanes.o structures_FLAGS.o
	$(CC) $(FL) test_lanes.o lanes_FLAGS.o structures_FLAGS.o -lm -o test_lanes
test_lanes.o: Test/test_lanes.c
	$(CC) -c $(CFLAGS) Test/test_lanes.c

jeuSDL_FLAGS.o : jeuSDL.c jeuSDL.h
	$(CC) -c $(CFLAGS) jeuSDL.c jeuSDL.h

test_IA: IA.o test_IA.o lanes_FLAGS.o structures_FLAGS.o dijkstra_FLAGS.o poulet_FLAGS.o
	$(CC) $(FL) test_IA.o lanes_FLAGS.o IA_FLAGS.o structures_FLAGS.o dijkstra_FLAGS.o poulet_FLAGS.o -lm -o test_IA
test_IA.o: Test/test_IA.c
	$(CC) -c $(CFLAGS) Test/test_IA.c
IA_FLAGS.o: IA.c IA.h dijkstra.h poulet.h
	$(CC) -c $(CFLAGS) IA.c IA.h
dijkstra_FLAGS.o: dijkstra.h
	$(CC) -c $(CFLAGS) dijkstra.c dijkstra.h

test_jeuSDL: jeuSDL_FLAGS.o test_jeuSDL.o lanes_FLAGS.o structures_FLAGS.o
	$(CC) $(FL) $(IMA) $(CFLAGS) $(SDLFLAGS) test_jeuSDL.o lanes_FLAGS.o jeuSDL_FLAGS.o structures_FLAGS.o -lm -o test_jeuSDL
test_jeuSDL.o: Test/test_jeuSDL.c
	$(CC) -c $(CFLAGS)  Test/test_jeuSDL.c

test_poulet: poulet_FLAGS.o test_poulet.o lanes_FLAGS.o structures_FLAGS.o
	$(CC) $(FL) test_poulet.o lanes_FLAGS.o poulet_FLAGS.o structures_FLAGS.o -lm -o test_poulet
test_poulet.o: Test/test_poulet.c
	$(CC) -c $(CFLAGS) Test/test_poulet.c
poulet_FLAGS.o : poulet.h
	$(CC) -c $(CFLAGS) poulet.c poulet.h


# Sans FLAGS
terminal: terminal.c structures.o lanes.o
	$(CC) terminal.c $(NCUR) structures.o lanes.o -lm -o terminal

jeu: jeu.c poulet.o menuSDL.o option.o lanes.o jeuSDL.o structures.o IA.o dijkstra.o
	$(CC) jeu.c poulet.o menuSDL.o option.o lanes.o jeuSDL.o structures.o IA.o dijkstra.o $(SDLFLAGS) -lSDL2 $(IMA) $(MUS) -o jeu

menuSDL.o:menuSDL.c option.h menuSDL.h
	$(CC) -c menuSDL.c option.h menuSDL.h
option.o: option.c
	$(CC) -c option.c

lanes: lanes.o structures.o
	$(CC) lanes.o structures.o -lm -o lanes
lanes.o: lanes.c lanes.h
	$(CC) -c lanes.c lanes.h

jeuSDL.o : jeuSDL.c jeuSDL.h
	$(CC) -c jeuSDL.c jeuSDL.h

IA.o: IA.c IA.h dijkstra.h poulet.h
	$(CC) -c IA.c IA.h
dijkstra.o: dijkstra.h
	$(CC) -c dijkstra.c dijkstra.h
poulet.o : poulet.h
	$(CC) -c poulet.c poulet.h


# Pour lancer
run_terminal:
	./terminal
run_jeu:
	./jeu
run_terminal_FLAGS:
	./terminal_FLAGS
run_jeu_FLAGS:
	./jeu_FLAGS

run_test_structures: test_structures
	./test_structures
run_test_lanes: test_lanes
	./test_lanes
run_test_IA: test_IA
	./test_IA
run_test_jeuSDL: test_jeuSDL
	./test_jeuSDL
run_test_poulet: test_poulet
	./test_poulet

# Pour nettoyer
clean:
	rm -f structures test_IA affichage jeu menuSDL test_menuSDL terminal test_structures test_lanes IA jeuSDL *.o *.h.pch *.h.gch test_jeuSDL
