#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"
#include "jeuSDL.h"

TabVisu* genereTabVisu(Map* map){

}

TabVisu* majTabVisu(TabVisu* tab, Lane* lane){

}

int randomNb(int mod){
    int num=rand();
    printf("dans fonc : %d \n", num);
    return num%mod;
}

void lanesSdlRondins(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, Lane* lane){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*50,-800+500-i+k*100+j*100,315,315};
        SDL_RenderCopy(renderer, texture_eau, NULL, &rect);
    }

    // + voir gestion des rondins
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

// Pour le début de la partie, on peut initialiser avec trois lanes de prairies, avec le poulet sur le seconde, au milieu. Et seulement ensuite on fait l'aléatoire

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

