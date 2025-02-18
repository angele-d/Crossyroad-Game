#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

int initWindowRenderer(SDL_Window** window, SDL_Renderer** renderer, int largeur, int hauteur)
{
    if(0 != SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER)){
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return -1;
    }
    *window = SDL_CreateWindow("Crossy-Road",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
                largeur,hauteur,SDL_WINDOW_SHOWN);
    if(NULL == *window){
        fprintf(stderr, "Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        return -1;
    }
    *renderer = SDL_CreateRenderer(*window,-1,SDL_RENDERER_ACCELERATED);
    if(NULL == *renderer){
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        return -1;
    }
    return 0;
}

SDL_Texture *CreerImageDebut(const char chemin[], SDL_Renderer *renderer)
{
    SDL_Surface *surface_temp = NULL; 
    SDL_Texture *texture = NULL;

    surface_temp = SDL_LoadBMP(chemin);
    if(NULL == surface_temp)
    {
        fprintf(stderr, "Erreur SDL_LoadBMP : %s\n", SDL_GetError());
        return NULL;
    }
    texture = SDL_CreateTextureFromSurface(renderer, surface_temp);
    SDL_FreeSurface(surface_temp);
    if(NULL == texture)
    {
        fprintf(stderr, "Erreur SDL_CreateTextureFromSurface : %s\n", SDL_GetError());
        return NULL;
    }
    return texture;
}

int InitTemporaire(SDL_Renderer* renderer){
    SDL_Color orange = {255, 127, 40, 255};
    if(0 != SDL_SetRenderDrawColor(renderer, orange.r, orange.g, orange.b, orange.a))
    {
        fprintf(stderr, "Erreur SDL_SetRenderDrawColor : %s\n", SDL_GetError());
        return -1;
    }
    
    if(0 != SDL_RenderClear(renderer))
    {
        fprintf(stderr, "Erreur SDL_SetRenderDrawColor : %s\n", SDL_GetError());
        return -1;
    }
    SDL_RenderPresent(renderer);
    return 0;
}

int main(){
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;
    SDL_Texture* plateau = NULL;

    if(-1 == initWindowRenderer(&window,&renderer,1000,680)){
        printf("Erreur fonction: initWindowRenderer (Création de fenêtre)\n");
        goto Quit;
    }
    /*plateau = CreerImageDebut("test.bmp",renderer);
    if(NULL == plateau){
        printf("Erreur fonction: CreerImageDebut (Format de l'image)\n");
        goto Quit;
    }*/
    InitTemporaire(renderer);

    SDL_Event event;
    SDL_bool leavePage = SDL_FALSE;
    while(!leavePage){
        SDL_PollEvent(&event);
        if(event.type == SDL_QUIT)
            leavePage = SDL_TRUE;
        if(event.type == SDL_KEYDOWN) //Touche pressée
            switch (event.key.keysym.scancode){
            case SDL_SCANCODE_RIGHT:
                printf("Flèche droite pressée\n");
                break;
            case SDL_SCANCODE_LEFT:
                printf("Flèche gauche pressée\n");
                break;
            case SDL_SCANCODE_UP:
                printf("Flèche haut pressée\n");
                break;
            case SDL_SCANCODE_DOWN:
                printf("Flèche bas pressée\n");
                break;
            }
        SDL_Delay(20);
    }
    /* Au dessus ^^^^
    BOUCLE D'AFFICHAGE SELON MOUVEMENT DU POULET 
    -> Faire des fonctions pour faire avancer le poulet dans l'image
        --> Je pense qu'il faudra opter pour du 2D parce que les pixels
        fonctionnent selon un tableau qu'il serait difficile à parcourir
        si on fait comme le jeu de base
    */

   /*
   ET MOUVEMENT DES TRAINS/VOITURES...
    - Faire avancer l'image (en ajoutant des trains/voitures/arbres...
        au fur et à mesure du parcours (avec delay je pense
        dans la boucle directement))*/


Quit:
    if(NULL != renderer){SDL_DestroyRenderer(renderer);}
    if(NULL != window){SDL_DestroyWindow(window);}
    if(NULL != plateau){SDL_DestroyTexture(plateau);}
    SDL_Quit();
    return 0;
}