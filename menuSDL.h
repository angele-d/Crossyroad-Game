#ifndef MENUSDL_H
#define MENUSDL_H
#include <SDL2/SDL.h>

typedef struct rectInfo{
    SDL_Rect rect;
    SDL_Texture* texture;
} RectInfo;

//Tableau de stockage des rectangles
RectInfo allRects[15]; 
#define LENALLRECTS 15
int nbRects = 0;

int checkRectAtPos(SDL_Point click);
void addRect(SDL_Rect rect, SDL_Texture* texture);
void drawRects(SDL_Renderer* renderer);
void libereAllRects();
int menuSDL();

#endif
