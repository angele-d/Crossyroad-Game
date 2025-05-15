#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

int option(SDL_Renderer* renderer, SDL_Texture* fondMenu,SDL_Event event){
    int leave = 0;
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
}
