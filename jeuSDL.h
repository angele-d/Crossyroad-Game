#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"
#include "structures.h"
#include "poulet.h"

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

int* lanesSdlRondins(SDL_Renderer* renderer, int i, int j, int r, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet,SDL_Texture* texture_rondin1, SDL_Texture* texture_rondin2, SDL_Texture* texture_rondin3,Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action);

int* lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int offsetXD, int offsetYD, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece,bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin,Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action);

int* laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action);

int* laneVisuSdlHerbe(Lane* lane);

int* laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int* tabVisu, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action);

int* laneSdlTrain(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece,int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action);

SDL_Rect genereRect(int i, int j, int r,int k);

void genereSdlVoiture(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_voiture, int i, int j, int offsetX, int orientationPoulet, int delais, SDL_Texture* spriteTexture, int numTuilePoulet, int pouletsurlane, int action);

void genereSdlRondin(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_rondin, int i, int j);

void genereSdlTrain(SDL_Renderer* renderer, SDL_Texture* texture_wagon, int i, int j, int coord);

void removeTexture(SDL_Texture* texture);

int* afficherPoulet(SDL_Renderer * renderer, int offsetX, int orientationPoulet, int delais, SDL_Texture* spriteTexture, SDL_Rect cuisse_rect, int action);

int* afficherPouletIA(SDL_Renderer* renderer, int i, int j, int k, bool* tabPiece, int delais, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8);
