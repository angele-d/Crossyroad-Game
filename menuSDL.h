#ifndef MENUSDL_H
#define MENUSDL_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

typedef struct rectInfo{
    SDL_Rect rect;
    SDL_Rect sprite;
    SDL_Texture* texture;
} RectInfo;

//Tableau de stockage des rectangles
#define LENALLRECTS 50


int checkRectAtPos(SDL_Point click, RectInfo allRects[], int nbRects);
RectInfo* addRect(SDL_Rect rect, SDL_Rect sprite, SDL_Texture* texture, RectInfo allRects[]);
void drawRects(SDL_Renderer* renderer, RectInfo* allRects, int nbRects);
void libereAllRects(RectInfo* allRects, int nbRects);
int* menuSDL(SDL_Window* window, SDL_Renderer* renderer,Mix_Chunk* play);

#endif
