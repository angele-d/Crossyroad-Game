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

TabVisu* majTabVisu(TabVisu* tab, Lane* lane){ 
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

int lanesSdlRondins(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, SDL_Texture* texture_rondin1, SDL_Texture* texture_rondin2, SDL_Texture* texture_rondin3){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        SDL_Rect spriteRect = {.x = 2*SPRITEWIDTH, .y = 1*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, textureDecor, &spriteRect, &rect);
        switch(lane->lenObstacle){
            case(1):
                genereSdlRondin(renderer, lane, texture_rondin1, i, j);
                break;
            case(2):
                genereSdlRondin(renderer, lane, texture_rondin2, i, j);
                break;
            case(3):
                genereSdlRondin(renderer, lane, texture_rondin3, i, j);
                break;
            default:
                break;
        }
    }
    for(int k=0; k<VIEWLENGTH; k++){
        if(pouletSurLane && numTuilePoulet==k){
            SDL_Rect cuisse_rect = genereRect(i, j, k);
            delais = afficherPoulet(renderer, k, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            break;
        }
    }
    return delais;
}

int lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int offsetXD, int offsetYD, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        SDL_Rect spriteRect = {.x = offsetXD*SPRITEWIDTH, .y = offsetYD*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, textureDecor, &spriteRect, &rect);
        if(pouletSurLane){
            if(numTuilePoulet == k){
                if(*(tabPiece+k)){
                    coin ++;
                    *(tabPiece+k)=false;
                }
                SDL_Rect cuisse_rect = genereRect(i, j, k);
                delais = afficherPoulet(renderer, k, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            }
        }
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return delais;
}

int laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin){
    bool* obstacles = lane->obstacle;
    int offsetXD;
    int offsetYD = 1;
    for (int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        if (*(obstacles+k)){
            offsetXD = 3;
        }
        else{
            offsetXD = 2;
        }
        SDL_Rect spriteRect = {.x = offsetXD*SPRITEWIDTH, .y = offsetYD*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, textureDecor, &spriteRect, &rect);
        if(pouletSurLane){
            if(numTuilePoulet == k){
                if(*(tabPiece+k)){
                    coin ++;
                    *(tabPiece+k)=false;
                }
                SDL_Rect cuisse_rect = genereRect(i, j, k);
                delais = afficherPoulet(renderer, k, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            }
        }
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return delais;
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

int laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int* tabVisu, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin){
    int offsetXD = 0;
    int offsetYD = 0;
    for (int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        switch(*(tabVisu +k)){
            case 0 :
                offsetXD = 1;
                offsetYD = 0;
                break;
            case 1 :
                offsetXD = 0;
                offsetYD = 0;
                break;
            case 2 : 
                offsetXD = 0;
                offsetYD = 1;
                break;
            case 3 :
                offsetXD = 3;
                offsetYD = 0;
                break;
            case 4 :
                offsetXD = 2;
                offsetYD = 0;
                break;
            default :
                break;
        }
        SDL_Rect spriteRect = {.x = offsetXD*SPRITEWIDTH, .y = offsetYD*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, textureDecor, &spriteRect, &rect);
        if(pouletSurLane){
            if(numTuilePoulet == k){
                if(*(tabPiece+k)){
                    coin ++;
                    *(tabPiece+k)=false;
                }
                SDL_Rect cuisse_rect = genereRect(i, j, k);
                delais = afficherPoulet(renderer, k, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            }
        }
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return delais;
}

int laneSdlTrain(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, int offsetY, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, k);
        SDL_Rect spriteRect = {.x = 1*SPRITEWIDTH, .y = 1*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, textureDecor, &spriteRect, &rect);
        if(pouletSurLane){
            if(numTuilePoulet == k){
                if(*(tabPiece+k)){
                    coin ++;
                    *(tabPiece+k)=false;
                }
                SDL_Rect cuisse_rect = genereRect(i, j, k);
                delais = afficherPoulet(renderer, k, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            }
        }
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return delais;
}

SDL_Rect genereRect(int i, int j, int k){
    SDL_Rect rect = {2250+i*2-j*260-(15-j)*116+k*144,350-i-(15-j)*72+k*72,360,540};
    return rect;
}

void genereSdlVoiture(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_voiture, int i, int j){
    for(int l=0; l < 15; l++){ // on regarde à chaque fois si il y a un obstacle mouvant et on récupère ses coordonnées
        SDL_Rect rect = {-38+2250-153*(lane->lenObstacle-1)+i*2-j*260-(15-j)*116+*(lane->coords+l)*18,19+350-i-(15-j)*72+*(lane->coords+l)*9,306+153*(lane->lenObstacle-1),459};
        SDL_RenderCopy(renderer, texture_voiture, NULL, &rect); 
    }
}

void genereSdlRondin(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_rondin, int i, int j){
    for(int l=0; l < 15; l++){ // on regarde à chaque fois si il y a un obstacle mouvant et on récupère ses coordonnées
        SDL_Rect rect = {-180+2250-180*(lane->lenObstacle-1)+i*2-j*260-(15-j)*116+*(lane->coords+l)*16,-90+350-i-(15-j)*72+*(lane->coords+l)*8,360+180*(lane->lenObstacle-1),540};
        SDL_RenderCopy(renderer, texture_rondin, NULL, &rect); 
    }

}

// SDL_Rect rect = {2250+i*2-j*260-(15-j)*116+*(lane->coords+l)*2+(8-8*direction)+144*((int)(VIEWLENGTH/2)+1),350-i-(15-j)*72+*(lane->coords+l)*1+(36-36*direction)+72*(1+(int)(VIEWLENGTH/2)),360+180*(1*lane->lenObstacle-1),540};
// lane->spacing

void genereSdlTrain(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_wagon, int i, int j, int coord){
    for(int l=0; l<8; l++){ // 7 = longueur du train, on peut la changer
        SDL_Rect rect = {-900-160+2250+150-150+i*2-j*260-(15-j)*116+l*146+coord*40,-450-75-80+150+350-i-(15-j)*74+l*72+coord*20, 288, 432};
        SDL_RenderCopy(renderer, texture_wagon, NULL, &rect);
    }
}


void removeTexture(SDL_Texture* texture){
    if(texture != NULL){
        SDL_DestroyTexture(texture);
    }
}

int afficherPoulet(SDL_Renderer * renderer, int k, int offsetX, int orientationPoulet, int delais, SDL_Texture* spriteTexture, SDL_Rect cuisse_rect){
    if(delais==3){ 
        if(orientationPoulet==0 || orientationPoulet==3){
            offsetX ++;
            offsetX = offsetX % 4;
        }
        else{
            offsetX ++;
            offsetX = offsetX % 3;
        }
        delais = 0;
    }
    else{
        delais ++;
    }
    SDL_Rect spriteRect = {.x = offsetX*SPRITEWIDTH, .y = orientationPoulet*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
    SDL_RenderCopy(renderer, spriteTexture, &spriteRect, &cuisse_rect);
    return delais;
}
