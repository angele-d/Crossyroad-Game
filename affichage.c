#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

int initWindowRenderer(SDL_Window* window, SDL_Renderer* renderer, int largeur, int hauteur)
{
    
    if(0 != SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER))
    {
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        return -1;
    }
    window = SDL_CreateWindow("Crossy-Road",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
                largeur,hauteur,SDL_WINDOW_RESIZABLE);
    if(NULL == window){
        fprintf(stderr, "Erreur SDL_CreateWindow : %s", SDL_GetError());
        return -1;
    }
    renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);
    if(NULL == renderer){
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s", SDL_GetError());
        return -1;
    }
    return 0;
}

int main(){
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;
    if(-1 == initWindowRenderer(window,renderer,600,480))
    {
        printf("Erreur fonction initWindowRenderer (Création de fenêtre)\n");
        goto Quit;
    }
    SDL_Delay(3000);



Quit:
    if(NULL != renderer){SDL_DestroyRenderer(renderer);}
    if(NULL != window){SDL_DestroyWindow(window);}
    SDL_Quit();
    return 0;
}