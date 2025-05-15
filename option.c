#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

int* option(SDL_Renderer* renderer, SDL_Texture* fondMenu,SDL_Event event, int bruit_poulet,int bruit_map){
    int leave = 0;
    int* p = malloc(sizeof(int)*2);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer,fondMenu,NULL,NULL);
    SDL_RenderPresent(renderer);
    while(leave == 0){
        SDL_PollEvent(&event);
        if(event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
            leave = 1;
        if(event.type == SDL_MOUSEBUTTONDOWN){//Bouton de la souris pressee
            if(event.button.button == SDL_BUTTON_LEFT && event.button.state == SDL_PRESSED){
                leave = 1;
            }
        }
    }
    *p = bruit_poulet;
    *(p+1) = bruit_map;
    return p;
}
