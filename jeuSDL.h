#include <stdbool.h>

typedef struct tabVisu{
    int* tab;
    struct tabVisu* next;
} TabVisu;

TabVisu* genereTabVisu(Map* map);

TabVisu* majTabVisu(TabVisu* tab, Lane* lane);

int randomNb(int mod);

void lanesSdlRondins(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, Lane* lane);

void lanesSdlRouteMultiple(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_route1, SDL_Texture* texture_route2, SDL_Texture* texture_route3, Lane* lane);

void lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_route, Lane* lane);

void laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, SDL_Texture* texture_nenuphar, Lane* lane);

int* laneVisuSdlHerbe(Lane* lane);

void laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_herbe_fleurie, SDL_Texture* texture_herbe, SDL_Texture* texture_caillou, SDL_Texture* texture_arbre, int* tabVisu);

