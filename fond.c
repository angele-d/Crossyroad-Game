#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[])
{
    SDL_Renderer *renderer = NULL;
    int statut = EXIT_FAILURE;

    if(0 != SDL_Init(SDL_INIT_VIDEO))
    {
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        goto Quit;
    }
    SDL_Window* window = SDL_CreateWindow("miam", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_SHOWN);

    if(NULL == window)
    {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s", SDL_GetError());
        goto Quit;
    }
     
    statut = EXIT_SUCCESS;
    renderer = SDL_CreateRenderer(window, -1,SDL_RENDERER_PRESENTVSYNC);
    SDL_Texture* texture = IMG_LoadTexture(renderer, "tiles.png");
    SDL_RenderClear(renderer);
    SDL_Color orange = {255, 127, 40, 255};
    for(int i=300;i>100;i--){
        SDL_SetRenderDrawColor(renderer,orange.r,orange.g,orange.b,orange.a);
        SDL_Rect rect = {300+i*3,-500+300-i,3000,3000};
        //SDL_RenderFillRect(renderer, &rect);
        SDL_RenderCopy(renderer, texture, NULL, &rect);
        SDL_RenderPresent(renderer);
        SDL_Delay(30);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
    }
Quit:
    if(NULL != renderer)
        SDL_DestroyRenderer(renderer);
    if(NULL != window)
        SDL_DestroyWindow(window);
    SDL_Quit();
    return statut;
}
