#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture){
    // Créer un rectangle pour mettre l'image du fond dedans
    SDL_Rect rect = {4000+i-j*400,-800+300-i,3000,3000};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
}

int* sens_dep(int sens,int bond, int* coord){
    switch (sens){
        case 1:
            printf("Flèche droite pressée\n");
            *coord += bond;
            *(coord+1) += bond;
            break;
        case 2:
            printf("Flèche gauche pressée\n");
            *coord -= bond;
            *(coord+1) -= bond;
            break;
        case 3:
            printf("Flèche haut pressée\n");
            *coord += bond;
            *(coord+1) -= bond;
            break;
        case 4:
            printf("Flèche bas pressée\n");
            *coord -= bond;
            *(coord+1) += bond;
            break;
        default:
            break;
        }
    return coord;
}

int* deplacement(SDL_Renderer *renderer, int sens, int* coord){
    //longueur du saut du poulet
    int bond = 10;
    coord = sens_dep(sens,bond, coord);
    switch(*(coord+2)){
        case 1:
            SDL_Texture* cuisse1 = IMG_LoadTexture(renderer, "cuisse.png");
            SDL_Rect cuisse_rect1 = {*coord,*(coord+1),300,300};
            SDL_RenderCopy(renderer, cuisse1, NULL, &cuisse_rect1);
            *(coord+2) += 1;
            break;
        case 2:
            SDL_Texture* cuisse2 = IMG_LoadTexture(renderer, "cuisse.png");
            SDL_Rect cuisse_rect2 = {*coord,*(coord+1),300,300};
            SDL_RenderCopy(renderer, cuisse2, NULL, &cuisse_rect2);
            *(coord+2) += 1;
            break;
        case 3:
            SDL_Texture* cuisse3 = IMG_LoadTexture(renderer, "cuisse.png");
            SDL_Rect cuisse_rect3 = {*coord,*(coord+1),300,300};
            SDL_RenderCopy(renderer, cuisse3, NULL, &cuisse_rect3);
            *(coord+2) += 1;
            break;
        case 4:
            SDL_Texture* cuisse4 = IMG_LoadTexture(renderer, "cuisse.png");
            SDL_Rect cuisse_rect4 = {*coord,*(coord+1),300,300};
            SDL_RenderCopy(renderer, cuisse4, NULL, &cuisse_rect4);
            *(coord+2) += 1;
            break;
        case 5:
            SDL_Texture* cuisse5 = IMG_LoadTexture(renderer, "cuisse.png");
            SDL_Rect cuisse_rect5 = {*coord,*(coord+1),300,300};
            SDL_RenderCopy(renderer, cuisse5, NULL, &cuisse_rect5);
            *(coord+2) = 0;
            break;
        default:
            break;
    }
    return coord;
}

int main(void){
    // Initialise la fenêtre
    SDL_Renderer *renderer = NULL;
    int statut = EXIT_FAILURE;

    if(0 != SDL_Init(SDL_INIT_VIDEO))
    {
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        goto Quit;
    }
    SDL_Window* window = SDL_CreateWindow("Jeu de le poulet", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_SHOWN);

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
    int coord_poulet[] = {300, -100, 0};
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
        *coord_poulet -= 1;
        *(coord_poulet+1) += 1;
        SDL_PollEvent(&event);
        // Pour pouvoir quitter avec Echap
        if(event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
            leavePage = SDL_TRUE;
        if(event.type == SDL_KEYDOWN)//Touche pressée
            if(*(coord_poulet+2) == 0){
                *(coord_poulet+2) = 1;
            }
            switch (event.key.keysym.scancode){
            case SDL_SCANCODE_RIGHT:
                printf("Flèche droite pressée\n");
                deplacement(renderer, 1, coord_poulet);
                break;
            case SDL_SCANCODE_LEFT:
                printf("Flèche gauche pressée\n");
                deplacement(renderer, 2, coord_poulet);
                break;
            case SDL_SCANCODE_UP:
                printf("Flèche haut pressée\n");
                deplacement(renderer, 3, coord_poulet);
                break;
            case SDL_SCANCODE_DOWN:
                printf("Flèche bas pressée\n");
                deplacement(renderer, 4, coord_poulet);
                break;
            default:
                break;
            }
            SDL_Rect cuisse_rect = {*coord_poulet,*(coord_poulet+1),300,300};
            SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);
        // Temps d'apparition de l'image à l'écran
        SDL_Delay(40);
        i = i-1;
        // Met à jour la fenêtre
        SDL_RenderPresent(renderer);
    }
    // Une fois qu'on a appuyé sur Echap
Quit:
    if (texture != NULL) {
        SDL_DestroyTexture(texture);
    }
    if (cuisse != NULL) {
        SDL_DestroyTexture(cuisse);
    }
    if(NULL != renderer)
        SDL_DestroyRenderer(renderer);
    if(NULL != window)
        SDL_DestroyWindow(window);
    SDL_Quit();
    return statut;
}
