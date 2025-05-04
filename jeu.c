#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "lanes.h"
#define RAND_MAX 1

int randomNb(void){
    srand(time(NULL));
    int num=rand();
    if (num >= 0.5){
        return 1;
    }
    else{
        return 0;
    }
}

void test(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture_herbe, SDL_Texture* texture_herbe_fleurie){
    // Créer un rectangle pour mettre l'image du fond dedans
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*120,-800+500-i+k*50,300,450};
        if(randomNb()==1){
            SDL_RenderCopy(renderer, texture_herbe, NULL, &rect);
        }
        else{
            SDL_RenderCopy(renderer, texture_herbe_fleurie, NULL, &rect);
        }
    }
}

void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture){
    // Créer un rectangle pour mettre l'image du fond dedans
    SDL_Rect rect = {4000+i-j*270,-800+500-i,3000,3000};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
}

int* sens_dep(int sens,int bond, int* coord){
    switch (sens){
        case 1:
            printf("Flèche droite pressée\n");
            *coord += bond*3;
            *(coord+1) += bond*2;
            break;
        case 2:
            printf("Flèche gauche pressée\n");
            *coord -= bond*3;
            *(coord+1) -= bond*2;
            break;
        case 3:
            printf("Flèche haut pressée\n");
            *coord += bond*3;
            *(coord+1) -= bond*2;
            break;
        case 4:
            printf("Flèche bas pressée\n");
            *coord -= bond*3;
            *(coord+1) += bond*2;
            break;
        default:
            break;
        }
    return coord;
}

int* deplacement(SDL_Renderer *renderer, int sens, int* coord,SDL_Texture *cuisse){
    //longueur du saut du poulet
    int bond =23;
    coord = sens_dep(sens,bond, coord);
    SDL_Rect cuisse_rect = {*coord,*(coord+1),300,300};
    switch(*(coord+2)){
        case 1:
        case 2:
        case 3:
        case 4:
            SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);
            *(coord+2) += 1;
            break;
        case 5:
            SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);
            *(coord+2) = 0;
            break;
        default:
            break;
    }
    return coord;
}

//. Pour le début de la partie, on peut initialiser avec trois lanes de prairies, avec le poulet sur le seconde, au milieu. Et seulement ensuite on fait l'aléatoire

void laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_herbe_fleurie, SDL_Texture* texture_herbe, SDL_Texture* texture_caillou, SDL_Texture* texture_arbre, Lane* lane){
    bool* obstacles = lane->obstacle;
    
    for (int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*50,-800+500-i+k*100+j*100,315,315};
        if (*(obstacles+k)){
            if(randomNb()==1){
                SDL_RenderCopy(renderer, texture_arbre, NULL, &rect);
            }
            else{
                SDL_RenderCopy(renderer, texture_caillou, NULL, &rect);
            }
        }
        else{
            if(randomNb()==1){
                SDL_RenderCopy(renderer, texture_herbe, NULL, &rect);
            }
            else{
                SDL_RenderCopy(renderer, texture_herbe_fleurie, NULL, &rect);
            }
        }
    }
}

void laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, SDL_Texture* texture_nenuphar, Lane* lane){
    bool* obstacles = lane->obstacle;
    for (int k=0; k<VIEWLENGTH; k++){
        if (*(obstacles+k)){
            SDL_Rect rect = {4000+i-j*270-k*50,-800+500-i+k*100+j*100,315,315};
            SDL_RenderCopy(renderer, texture_eau, NULL, &rect);
        }
        else{
            SDL_Rect rect = {4000+i-j*270-k*50,-800+500-i+k*100+j*100,315,315};
            SDL_RenderCopy(renderer, texture_nenuphar, NULL, &rect);
        }
    }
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
    SDL_Texture* cuisse = IMG_LoadTexture(renderer, "sprites/cuisse.png");

    //.Importation des textures 
    SDL_Texture* texture_herbe = IMG_LoadTexture(renderer, "sprites/herbe.png");
    SDL_Texture* texture_herbe_fleurie = IMG_LoadTexture(renderer, "sprite/herbe_fleurs.png");
    SDL_Texture* texture_arbre = IMG_LoadTexture(renderer, "sprites/arbre.png");
    SDL_Texture* texture_caillou = IMG_LoadTexture(renderer, "sprite/caillou.png");
    SDL_Texture* texture_eau = IMG_LoadTexture(renderer, "sprites/eau.png");
    SDL_Texture* texture_nenuphar = IMG_LoadTexture(renderer, "sprites/nenuphar.png");
    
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
        for(int j=0;j<20;j++){
            test(renderer,i,j, texture_herbe, texture_herbe);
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
                    deplacement(renderer, 1, coord_poulet,cuisse);
                    break;
                case SDL_SCANCODE_LEFT:
                    printf("Flèche gauche pressée\n");
                    deplacement(renderer, 2, coord_poulet,cuisse);
                    break;
                case SDL_SCANCODE_UP: //ici à modifier pour aussi faire bouger le fond
                    printf("Flèche haut pressée\n");
                    deplacement(renderer, 3, coord_poulet,cuisse);
                    i=i-23;
                    *coord_poulet -= 23;
                    *(coord_poulet+1) += 23;
                    break;
                case SDL_SCANCODE_DOWN:
                    printf("Flèche bas pressée\n");
                    deplacement(renderer, 4, coord_poulet,cuisse);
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
