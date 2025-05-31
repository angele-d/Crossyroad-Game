#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"
#include "structures.h"

#define SPRITEWIDTH 30
#define SPRITEHEIGHT 45

typedef struct tabVisu{
    int* tab;
    struct tabVisu* next;
} TabVisu;

void removeTabVisu(TabVisu* tab);

TabVisu* createVisu(void);

int* TabVisuY(TabVisu* tab, int y);

TabVisu* genereTabVisuMap(Map* map, TabVisu* tab);

int* genereTabVisuLane(Lane* lane);

TabVisu* majTabVisu(TabVisu* tab, Lane* lane);

bool emptyTabVisu(TabVisu* tab);

TabVisu* addTabToTabVisu(int* tab, TabVisu* tabVisu);

TabVisu* tabVisuCopy(TabVisu* tab);

int randomNb(int mod);

void lanesSdlRondins(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet);

void lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_route, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece,bool* tabPiece, int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet);

void laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, SDL_Texture* texture_nenuphar, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet);

int* laneVisuSdlHerbe(Lane* lane);

void laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_herbe_fleurie, SDL_Texture* texture_herbe, SDL_Texture* texture_caillou, SDL_Texture* texture_arbre, SDL_Texture* texture_souche, int* tabVisu, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet);

void laneSdlTrain(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_rail, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece,int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet);

SDL_Rect genereRect(int i, int j, int k);

void genereSdlVoiture(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_voiture, int i, int j);

void genereSdlRondin(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_rondin, int i, int j);

void genereSdlTrain(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_wagon, int i, int j, int coord);

void removeTexture(SDL_Texture* texture);

void afficherPoulet(SDL_Renderer * renderer, int k, int offsetX, int offsetY, int orientationPoulet, int delais, SDL_Texture* spriteTexture, SDL_Rect cuisse_rect);
