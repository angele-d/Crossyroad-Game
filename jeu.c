#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "lanes.h"

int randomNb(int mod){
    int num=rand();
    printf("dans fonc : %d \n", num);
    return num%mod;
}

void test(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture_herbe, SDL_Texture* texture_herbe_fleurie, SDL_Texture* texture_souche ,SDL_Texture* texture_arbre, SDL_Texture* texture_caillou){
    // Créer un rectangle pour mettre l'image du fond dedans
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*120,-800+500-i+k*50,300,450};
        int m = randomNb(2);
        if(m==0){
            m=randomNb(2);
            if(m==0){
                SDL_RenderCopy(renderer, texture_herbe, NULL, &rect);
            }
            else{
                SDL_RenderCopy(renderer, texture_herbe_fleurie, NULL, &rect);
            }
        }
        else{
            m=randomNb(3);
            if(m==0){
                SDL_RenderCopy(renderer, texture_arbre, NULL, &rect);
            }
            else{
                if (m==1){
                    SDL_RenderCopy(renderer, texture_souche, NULL, &rect);
                }
                else{
                    SDL_RenderCopy(renderer, texture_caillou, NULL, &rect);
                }
            }
        }
    }
}

int* laneVisuSdlHerbe(Lane* lane){
    int* res = malloc(sizeof(int)*VIEWLENGTH);
    for(int i=0; i<VIEWLENGTH; i++){
        if(*(lane->obstacle+i)){
            *(res+i)=randomNb(2)+2;
        }
        else{
            *(res+i)=randomNb(2);
        }
    }
    return res;
}

void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture){
    // Créer un rectangle pour mettre l'image du fond dedans
    SDL_Rect rect = {2500+i-j*270-(15-j)*135,-100+500-i-(15-j)*90,3000,3000};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
}

// Pour le début de la partie, on peut initialiser avec trois lanes de prairies, avec le poulet sur le seconde, au milieu. Et seulement ensuite on fait l'aléatoire

void laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_herbe_fleurie, SDL_Texture* texture_herbe, SDL_Texture* texture_caillou, SDL_Texture* texture_arbre, int* tabVisu){
    for (int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*50,-800+500-i+k*100+j*100,315,315};
        if (*(tabVisu+k)==1){
            SDL_RenderCopy(renderer, texture_herbe, NULL, &rect);
        }
        else{
            if(*(tabVisu+k)==2){
                SDL_RenderCopy(renderer, texture_herbe_fleurie, NULL, &rect);
            }
            else{
                if(*(tabVisu+k)==3){
                    SDL_RenderCopy(renderer, texture_caillou, NULL, &rect);
                }
                else{
                    SDL_RenderCopy(renderer, texture_arbre, NULL, &rect);
                }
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

void lanesSdlRouteMultiple(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_route1, SDL_Texture* texture_route2, SDL_Texture* texture_route3, Lane* lane){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*50,-800+500-i+k*100+j*100,315,315};
        switch(k&3){
            case (0):
                SDL_RenderCopy(renderer, texture_route1, NULL, &rect);
            case (1):
                SDL_RenderCopy(renderer, texture_route2, NULL, &rect);
            case (2):
                SDL_RenderCopy(renderer, texture_route3, NULL, &rect);
        }
    }
    // + voir comment gérer les voitures

}

void lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_route, Lane* lane){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*50,-800+500-i+k*100+j*100,315,315};
        SDL_RenderCopy(renderer, texture_route, NULL, &rect);
    }

    // + voir comment gérer les voitures
}

void lanesSdlRondins(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, Lane* lane){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*50,-800+500-i+k*100+j*100,315,315};
        SDL_RenderCopy(renderer, texture_eau, NULL, &rect);
    }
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

int main(void){
    srand(time(NULL));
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

    // Importation des textures 
    SDL_Texture* texture_herbe = IMG_LoadTexture(renderer, "sprites/herbe.png");
    SDL_Texture* texture_herbe_fleurie = IMG_LoadTexture(renderer, "sprites/herbe_fleurs.png");
    SDL_Texture* texture_arbre = IMG_LoadTexture(renderer, "sprites/arbre.png");
    SDL_Texture* texture_caillou = IMG_LoadTexture(renderer, "sprites/caillou.png");
    SDL_Texture* texture_souche = IMG_LoadTexture(renderer, "sprites/souche_arbre.png");
    SDL_Texture* texture_eau = IMG_LoadTexture(renderer, "sprites/eau.png");
    SDL_Texture* texture_nenuphar = IMG_LoadTexture(renderer, "sprites/nenuphar.png");
    SDL_Texture* texture_route_deb1 = IMG_LoadTexture(renderer, "sprites/route_debut_1.png");
    SDL_Texture* texture_route_deb2 = IMG_LoadTexture(renderer, "sprites/route_debut_2.png");
    SDL_Texture* texture_route_deb3 = IMG_LoadTexture(renderer, "sprites/route_debut_3.png");
    SDL_Texture* texture_route_unique = IMG_LoadTexture(renderer, "sprites/route_unique.png");
    SDL_Texture* texture_route_milieu1 = IMG_LoadTexture(renderer, "sprites/route_milieu_1.png");
    SDL_Texture* texture_route_milieu2 = IMG_LoadTexture(renderer, "sprites/route_milieu_2.png");
    SDL_Texture* texture_route_milieu3 = IMG_LoadTexture(renderer, "sprites/route_milieu_3.png");
    SDL_Texture* texture_route_fin = IMG_LoadTexture(renderer, "sprites/route_fin.png");
    
    SDL_Rect cuisse_rect = {-200,-200,300,300};
    SDL_Event event;
    SDL_bool leavePage = SDL_FALSE;
    int i=300;
    // Coordonnées du poulet initiales
    int coord_poulet[] = {300, -100, 0};
    SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);

// Pour faire le défilement et mettre à jour la map, on va faire attention au défilement i, à chaque fois que la lane a atteint la position initiale de la suivant, on réinitialisa i et on avance les lanes sur la map
// il faut juste déterminer ce i pour qu'il n'y ait pas de saut
// et faier attention à chaque fois qu'on génère une nouvelle lane, si c'est de la prairie de bien avoir le tableau associé et de bien le conserver puis de bien le free
// pour la map, faire plus que nécessaire, ie ne pas générer toutes les lanes de la map pour pouvoir anticiper celles d'avant (cf routes)

    while(!leavePage){
        // Nettoie la page avant de faire apparaître le reste
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Céer les multiples bandes de la map

        for(int j=0;j<15;j++){
            Lane* lane ; // doit prendre la j-ième lane de la map
            switch(lane->type){
                case('p'):
                    laneSdlHerbe(renderer, i, j, texture_herbe_fleurie, texture_herbe, texture_caillou, texture_arbre, tabvisu associé à la lane);
                case('t'):
                case('l'):
                    laneSdlRiviereLylipad(renderer ,i , j, texture_eau, texture_nenuphar,lane);
                case('r'): 
                    if("oulala c'est une route unique"){
                        // à voir de distninguer les fin de route et les routes toute seules  lanesSdlRouteSimple(renderer, i, j, texture_route_unique, lane);
                    }
                    else{
                        // là ça depend de si début ou milieu de route
                    }
                case('b'):
                    lanesSdlRondins(renderer, i, j, texture_eau, lane);
    }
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
