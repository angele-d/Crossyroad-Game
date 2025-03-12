#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture){
    SDL_Rect rect = {4000+i*3-j*400,-800+300-i,3000,3000};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
}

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
    SDL_Texture* cuisse = IMG_LoadTexture(renderer, "cuisse.png");
    SDL_Rect cuisse_rect = {-200,-200,300,300};
    SDL_Event event;
    SDL_bool leavePage = SDL_FALSE;
    int i=300;
    int x = 300;
    int y = -100;
    SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);

    while(!leavePage){
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        for(int j=20;j>0;j--){
            fond(renderer,i,j, texture);
        }
        SDL_PollEvent(&event);
        if(event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
            leavePage = SDL_TRUE;
        if(event.type == SDL_KEYDOWN) //Touche pressée
            switch (event.key.keysym.scancode){
            case SDL_SCANCODE_RIGHT:
                printf("Flèche droite pressée\n");
                x = x + 12;
                y = y + 3;
                break;
            case SDL_SCANCODE_LEFT:
                printf("Flèche gauche pressée\n");
                x = x - 12;
                y = y - 3;
                break;
            case SDL_SCANCODE_UP:
                printf("Flèche haut pressée\n");
                x = x + 3;
                y = y - 12;
                break;
            case SDL_SCANCODE_DOWN:
                printf("Flèche bas pressée\n");
                x = x - 3;
                y = y + 12;
                break;
            }
            SDL_Rect cuisse_rect = {x,y,300,300};
            SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);
        SDL_Delay(30);
        i = i-1;
        SDL_RenderPresent(renderer);
    }
Quit:
    if(NULL != renderer)
        SDL_DestroyRenderer(renderer);
    if(NULL != window)
        SDL_DestroyWindow(window);
    SDL_Quit();
    return statut;
}
