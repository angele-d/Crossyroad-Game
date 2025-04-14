#ifndef MENUSDL_H
#define MENUSDL_H
#include <SDL2/SDL.h>

typedef struct rectInfo{
    SDL_Rect rect;
    SDL_Texture* texture;
} RectInfo;

//Tableau de stockage des rectangles
RectInfo allRects[10]; 
int nbRects = 0;

int checkPosOnMenu(SDL_Renderer* renderer,SDL_Point click);
int menuSDL();

#endif