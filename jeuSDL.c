#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"
#include "jeuSDL.h"
#include "structures.h"

void removeTabVisu(TabVisu* tab){
    if(tab == NULL){return;}
    if(tab->next==NULL){
        if(tab->tab != NULL){
            free(tab->tab);
        }
        free(tab);
    }
    else{
        removeTabVisu(tab->next);
        if(tab->tab != NULL){
            free(tab->tab);
        }
        free(tab);
    }
}
TabVisu* createVisu(void){
    TabVisu* tab = malloc(sizeof(TabVisu));
    tab->tab = NULL;
    tab->next = NULL;
    return tab;
}

int* TabVisuY(TabVisu* tab, int y){
    while(y>0){
        tab = tab -> next;
        y--;
    }
    return tab -> tab;
}

TabVisu* genereTabVisuMap(Map* map, TabVisu* tab){  // Pas hyper optimisé
    removeTabVisu(tab);
    tab = createVisu();
    if(map==NULL){
        return tab;
    }
    else{
        if(map->lane==NULL){
            return tab;
        }
        else{
            int* test;
            test = genereTabVisuLane(map->lane);
            tab->tab = test;
            tab->next = NULL;
            if(map->next != NULL){
                tab->next = genereTabVisuMap(map->next, tab->next);
            }
            return tab;
        }
    } 
}

int* genereTabVisuLane(Lane* lane){
    if(lane->type == 'p'){
        int* t = malloc(sizeof(int)*15);
        for(int i=0; i<15; i++){
            if(*(lane->obstacle+i)){
                *(t+i)=randomNb(3)+2;
            }
            else{
                *(t+i)=randomNb(2);
            }
        }
        return t;
    }
    else{
        return NULL;
    }
}

TabVisu* majTabVisu(TabVisu* tab, Lane* lane){ // on ajoute la lane là, donc d'abord on va faire de la place (on le fait normalement que avec des maps d'environ 15 lanes de long)
    if(tab==NULL){
        tab->tab = genereTabVisuLane(lane);
        tab->next = NULL;
        return tab;
    }
    else{
        int* new = genereTabVisuLane(lane);
        if(tab->next==NULL){
            free(tab->tab);
            tab->tab = new;
            return tab;
        }
        else{
            // on enlève la première lane qu'on avait ajouté
            TabVisu* tbis = tab->next;
            while(tbis->next->next != NULL){
                tbis = tbis->next;
            }
            if(tbis->next->tab != NULL){
                free(tbis->next->tab);
            }
            free(tbis->next);
            tbis->next = NULL;
            // on ajoute la nouvelle
            TabVisu* tab_new = malloc(sizeof(TabVisu));
            tab_new -> tab = new;
            tab_new -> next = tab;
            return tab_new;
        }
    }
}

bool emptyTabVisu(TabVisu* tab){
    return (tab==NULL) || (tab->tab == NULL && tab->next == NULL);
}

TabVisu* addTabToTabVisu(int* tab, TabVisu* tabVisu){
    if (tabVisu != NULL && emptyTabVisu(tabVisu)){
        tabVisu ->tab = tab;
        return tabVisu;
    }
    TabVisu* res = createVisu();
    res->next = tabVisu;
    res->tab = tab;
    return res;
}

TabVisu* tabVisuCopy(TabVisu* tab){
    TabVisu* copiedTab = NULL;
    TabVisu* current = tab;

    while(!emptyTabVisu(current)){
        int* tab = current->tab;
        int* copiedInt = tabIntCopy(tab);
        
        copiedTab=addTabToTabVisu(copiedInt, copiedTab);
        current=current->next;
    }
    // On remet dans le bon ordre
    TabVisu* res = NULL;
    current = copiedTab;

    while(!emptyTabVisu(current)){
        res = addTabToTabVisu(res, current->tab);
        current = current->next;
    }

    while(!emptyTabVisu(copiedTab)){
        TabVisu* tabFree = copiedTab;
        copiedTab=copiedTab->next;
        free(tabFree);
    }
    
    return res;
}

int randomNb(int mod){
    int num=rand();
    return num%mod;
}

void lanesSdlRondins(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, Lane* lane){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        SDL_RenderCopy(renderer, texture_eau, NULL, &rect);
    }

    // + voir gestion des rondins
}

void lanesSdlRouteMultiple(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_route1, SDL_Texture* texture_route2, SDL_Texture* texture_route3, Lane* lane){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        switch(k%3){
            case (0):
                SDL_RenderCopy(renderer, texture_route1, NULL, &rect);
                break;
            case (1):
                SDL_RenderCopy(renderer, texture_route2, NULL, &rect);
                break;
            case (2):
                SDL_RenderCopy(renderer, texture_route3, NULL, &rect);
                break;
        }
    }
    // + voir comment gérer les voitures

}

void lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_route, Lane* lane){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        SDL_RenderCopy(renderer, texture_route, NULL, &rect);
    }

    // + voir comment gérer les voitures
}

void laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_eau, SDL_Texture* texture_nenuphar, Lane* lane){
    bool* obstacles = lane->obstacle;
    for (int k=0; k<VIEWLENGTH; k++){
        if (*(obstacles+k)){
            SDL_Rect rect = genereRect(i, j, k);
            SDL_RenderCopy(renderer, texture_eau, NULL, &rect);
        }
        else{
            SDL_Rect rect = genereRect(i, j, k);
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

void laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_herbe_fleurie, SDL_Texture* texture_herbe, SDL_Texture* texture_caillou, SDL_Texture* texture_arbre, SDL_Texture* texture_souche, int* tabVisu){
    for (int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        switch(*(tabVisu +k)){
            case 0 :
                SDL_RenderCopy(renderer, texture_herbe, NULL, &rect);
                break;
            case 1 :
                SDL_RenderCopy(renderer, texture_herbe_fleurie, NULL, &rect);
                break;
            case 2 : 
                SDL_RenderCopy(renderer, texture_caillou, NULL, &rect);
                break;
            case 3 :
                SDL_RenderCopy(renderer, texture_arbre, NULL, &rect);
                break;
            case 4 :
                SDL_RenderCopy(renderer, texture_souche, NULL, &rect);
                break;
        }
    }
}

void laneSdlTrain(SDL_Renderer* renderer, int i, int j, SDL_Texture* texture_rail){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        SDL_RenderCopy(renderer, texture_rail, NULL, &rect);
    }
    // + ajouter gestion des wagons
}

SDL_Rect genereRect(int i, int j, int k){
    SDL_Rect rect = {2250+i*2-j*260-(15-j)*116+k*144,350-i-(15-j)*72+k*72,360,540};
    return rect;
}


// {2500+1500+i-j*270-(15-j)*135,-100-700+500-i-(15-j)*90,3000,3000} -> celui qui marche avec tiles.png
// ou
// {4000-2000+i-j*270-k*50,-800+400+500-i+k*100+j*100,315,315}
// ou
//{4000+i-j*270-k*120,-800+500-i+k*50,300,450} -> ce qui marche dans test = epilepsie

// à faire : 
// inverser l'ordre des k (au lieu de faire de 0 à viewlenght -1, faire de viewlenght-1 à 0) (pour peintre)
//gérer la position de départ des lanes
// OMG mais POURQUOI y'a que de la punaise d'eau et des arbres ??

