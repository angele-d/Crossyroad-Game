#ifndef MENUSDL_H
#define MENUSDL_H
#include <SDL2/SDL.h>

typedef struct rectInfo{
    SDL_Rect rect;
    SDL_Rect sprite;
    SDL_Texture* texture;
} RectInfo;

//Tableau de stockage des rectangles
#define LENALLRECTS 25


int checkRectAtPos(SDL_Point click);
void addRect(SDL_Rect rect, SDL_Rect sprite, SDL_Texture* texture);
void drawRects(SDL_Renderer* renderer);
void libereAllRects(void);
int* menuSDL(SDL_Window* window, SDL_Renderer* renderer,int coin);

#endif
