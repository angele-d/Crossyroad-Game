#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture){
    // Créer un rectangle pour mettre l'image du fond dedans
    SDL_Rect rect = {4000+i-j*400,-800+300-i,3000,3000};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
}

//longueur du saut du poulet
int bond = 100;

int main(int argc, char *argv[]){
    // Initialise la fenêtre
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
    // Créer ce qui va nous permettre de dessiner et d'agir sur la fenêtre
    renderer = SDL_CreateRenderer(window, -1,SDL_RENDERER_PRESENTVSYNC);

    SDL_Texture* texture = IMG_LoadTexture(renderer, "tiles.png");
    SDL_Texture* cuisse = IMG_LoadTexture(renderer, "cuisse.png");
    SDL_Rect cuisse_rect = {-200,-200,300,300};
    SDL_Event event;
    SDL_bool leavePage = SDL_FALSE;
    int i=300;
    // Coordonnées du poulet
    int x = 300;
    int y = -100;
    SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);

    while(!leavePage){
        // Nettoie la page avant de faire apparaître le reste
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        // Céer les multiples bandes
        for(int j=20;j>0;j--){
            fond(renderer,i,j, texture);
        }
        // Fait bouger le poulet avec le fond
        x -= 1;
        y += 1;
        SDL_PollEvent(&event);
        // Pour pouvoir quitter avec Echap
        if(event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
            leavePage = SDL_TRUE;
        if(event.type == SDL_KEYDOWN)//Touche pressée
            switch (event.key.keysym.scancode){
            case SDL_SCANCODE_RIGHT:
                printf("Flèche droite pressée\n");
                x = x + bond;
                y = y + bond;
                break;
            case SDL_SCANCODE_LEFT:
                printf("Flèche gauche pressée\n");
                x = x - bond;
                y = y - bond;
                break;
            case SDL_SCANCODE_UP:
                printf("Flèche haut pressée\n");
                x = x + bond;
                y = y - bond;
                break;
            case SDL_SCANCODE_DOWN:
                printf("Flèche bas pressée\n");
                x = x - bond;
                y = y + bond;
                break;
            default:
                break;
            }
            SDL_Rect cuisse_rect = {x,y,300,300};
            SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);
        // Temps d'apparition de l'image à l'écran
        SDL_Delay(30);
        i = i-1;
        // Met à jour la fenêtre
        SDL_RenderPresent(renderer);
    }
    // Une fois qu'on a appuyé sur Echap
Quit:
    if(NULL != renderer)
        SDL_DestroyRenderer(renderer);
    if(NULL != window)
        SDL_DestroyWindow(window);
    SDL_Quit();
    return statut;
}
