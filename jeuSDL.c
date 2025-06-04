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
        res = addTabToTabVisu(current->tab, res);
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

int* lanesSdlRondins(SDL_Renderer* renderer, int i, int j, int r, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, SDL_Texture* texture_rondin1, SDL_Texture* texture_rondin2, SDL_Texture* texture_rondin3, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action){
    int* u;
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, 0, k);
        SDL_Rect spriteRect = {.x = 2*SPRITEWIDTH, .y = 1*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, textureDecor, &spriteRect, &rect);
        switch(lane->lenObstacle){
            case(1):
                genereSdlRondin(renderer, lane, texture_rondin1, i+70, j);
                break;
            case(2):
                genereSdlRondin(renderer, lane, texture_rondin2, i+30, j);
                break;
            case(3):
                genereSdlRondin(renderer, lane, texture_rondin3, i-10, j);
                break;
            default:
                break;
        }
    }
    for(int k=0; k<VIEWLENGTH; k++){
        if(pouletSurLane && numTuilePoulet==k){
            if(!lane->direction){
                r=r*(-1);
            }
            int a = 0;
            if(action==1){
                if(offsetX==2){
                    a=53;
                }
                else if(offsetX==3){
                    a=35;
                }
                else if(offsetX==4){
                    a=18;
                }
            }
            SDL_Rect cuisse_rect = {2250+i*2-j*260-(15-j)*116+numTuilePoulet*140,350-i-(15-j)*72+numTuilePoulet*70-a,360,540};
            int* u = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect, action);
            u[0] = delais;
            u[1] = offsetX;
        }
        else{
            u = malloc(sizeof(int)*3);
            u[0]=delais;
            u[1]=offsetX;
            u[2]=0;
        }
        afficherPouletIA(renderer, i, j, k, NULL, delais, 0, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
    }
    return u;
}

int* lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int offsetXD, int offsetYD, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action){
    int* u;
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, 0, k);
        SDL_Rect spriteRect = {.x = offsetXD*SPRITEWIDTH, .y = offsetYD*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, textureDecor, &spriteRect, &rect);
        if(pouletSurLane){
            if(numTuilePoulet == k){
                if(*(tabPiece+k)){
                    coin ++;
                    *(tabPiece+k)=false;
                }
                int a = 0;
                if(action==1){
                    if(offsetX==2){
                        a=53;
                    }
                    else if(offsetX==3){
                        a=35;
                    }
                    else if(offsetX==4){
                        a=18;
                    }
                }
                SDL_Rect cuisse_rect = {2250+i*2-j*260-(15-j)*116+numTuilePoulet*140,350-i-(15-j)*72+numTuilePoulet*70-a,360,540};
                int* u = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect, action);
                u[0]=delais;
                u[1]=offsetX;
                u[2]=coin;
            }
        }
        else{
            u = malloc(sizeof(int)*3);
            u[0]=delais;
            u[1]=offsetX;
            u[2]=0;
        }
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
        afficherPouletIA(renderer, i, j, k, tabPiece, delais, coin, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
    }
    return u;
}

int* laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action){
    bool* obstacles = lane->obstacle;
    int* u;
    int offsetXD;
    int offsetYD = 1;
    for (int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, 0, k);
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
                int a = 0;
                if(action==1){
                    if(offsetX==2){
                        a=53;
                    }
                    else if(offsetX==3){
                        a=35;
                    }
                    else if(offsetX==4){
                        a=18;
                    }
                }
                SDL_Rect cuisse_rect = {2250+i*2-j*260-(15-j)*116+numTuilePoulet*140,350-i-(15-j)*72+numTuilePoulet*70-a,360,540};
                u = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect, action);
                u[0]=delais;
                u[1]=offsetX;
                u[2]=coin;
            }
        }
        else{
            u = malloc(sizeof(int)*3);
            u[0]=delais;
            u[1]=offsetX;
            u[2]=0;
        }
        afficherPouletIA(renderer, i, j, k, tabPiece, delais, coin, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return u;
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

int* laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int* tabVisu, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action){
    int offsetXD = 0;
    int offsetYD = 0;
    int* u;
    for (int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, 0, k);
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
                int a = 0;
                if(action==1){
                    if(offsetX==2){
                        a=53;
                    }
                    else if(offsetX==3){
                        a=35;
                    }
                    else if(offsetX==4){
                        a=18;
                    }
                }
                SDL_Rect cuisse_rect = {2250+i*2-j*260-(15-j)*116+numTuilePoulet*140,350-i-(15-j)*72+numTuilePoulet*70-a,360,540};
                int* u = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect, action);
                u[0]=delais;
                u[1]=offsetX;
                u[2]=coin;
            }
        }
        else{
            u = malloc(sizeof(int)*3);
            u[0]=delais;
            u[1]=offsetX;
            u[2]=0;
        }
        afficherPouletIA(renderer, i, j, k, tabPiece, delais, coin, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return u;
}

int* laneSdlTrain(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8, int action){
    int* u;
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, 0, k);
        SDL_Rect spriteRect = {.x = 1*SPRITEWIDTH, .y = 1*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, textureDecor, &spriteRect, &rect);
        if(pouletSurLane){
            if(numTuilePoulet == k){
                if(*(tabPiece+k)){
                    coin ++;
                    *(tabPiece+k)=false;
                }
                int a = 0;
                if(action==1){
                    if(offsetX==2){
                        a=53;
                    }
                    else if(offsetX==3){
                        a=35;
                    }
                    else if(offsetX==4){
                        a=18;
                    }
                }
                SDL_Rect cuisse_rect = {2250+i*2-j*260-(15-j)*116+numTuilePoulet*140,350-i-(15-j)*72+numTuilePoulet*70-a,360,540};
                int* u = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect, action);
                u[0]=delais;
                u[1]=offsetX;
                u[2]=coin;
            }
        }
        else{
            u = malloc(sizeof(int)*3);
            u[0]=delais;
            u[1]=offsetX;
            u[2]=0;
        }
        afficherPouletIA(renderer, i, j, k, tabPiece, delais, coin, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return u;
}

// Genere les tuiles des lanes, i = scrolling, j = numéro de la lane(lane 0 = en haut à droite), r(souvent 0), k = numéro de la tuile(tuile 0 en haut à gauche)
SDL_Rect genereRect(int i, int j, int r, int k){
    SDL_Rect rect = {r*2+2250+i*2-j*260-(15-j)*116+k*140,r+350-i-(15-j)*72+k*70,360,540};
    return rect;
}

void genereSdlVoiture(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_voiture, int i, int j, int offsetX, int orientationPoulet, int delais, SDL_Texture* spriteTexture, int numTuilePoulet, int pouletsurlane, int action){
    if(j<15 && j >= 0){
        for(int k=0; k<15; k++){
            if(*(lane->coords+k) != -1 && *(lane->coords+k)<numTuilePoulet*10){
                //si on a une coordonnée plus petite
                SDL_Rect rect = {2250+i*2-(j+1)*260-(15-j)*116+*(lane->coords+k)*14,350-i-(15-j-1)*72+*(lane->coords+k)*7, 306+153*(lane->lenObstacle-1), 459};
                SDL_RenderCopy(renderer, texture_voiture, NULL, &rect);   
            }
        }
        if(pouletsurlane==1){
            int a = 0;
            if(action==1){
                if(offsetX==2){
                    a=53;
                }
                else if(offsetX==3){
                    a=35;
                }
                else if(offsetX==4){
                    a=18;
                }
            }
            SDL_Rect cuisse_rect = {2250+i*2-j*260-(15-j)*116+numTuilePoulet*140,350-i-(15-j)*72+numTuilePoulet*70-a,360,540};
            int* u = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect, action);
            u[0]=delais;
            u[1]=offsetX;
        }
        for(int k=0; k<15; k++){
            if(*(lane->coords+k) != -1 && *(lane->coords+k) >= numTuilePoulet*10){
                //si on a une coordonnée plus petite
                SDL_Rect rect = {2250+i*2-(j+1)*260-(15-j)*116+*(lane->coords+k)*14,350-i-(15-j-1)*72+*(lane->coords+k)*7, 306+153*(lane->lenObstacle-1), 459};
                SDL_RenderCopy(renderer, texture_voiture, NULL, &rect);   
            }
        }
    }
}

void genereSdlRondin(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_rondin, int i, int j){
    if(j<15 && j >= 0){
        for(int k=0; k<15; k++){
            if(*(lane->coords+k) != -1){
                //si on a une coordonnée plus petite
                SDL_Rect rect = {2250+i*2-(j+1)*260-(15-j)*116+*(lane->coords+k)*14,350-i-(15-j-1)*72+*(lane->coords+k)*7, 306+153*(lane->lenObstacle-1), 459};
                SDL_RenderCopy(renderer, texture_rondin, NULL, &rect);   
            }
        }
    }
}

void genereSdlTrain(SDL_Renderer* renderer, SDL_Texture* texture_wagon, int i, int j, int coord){
    for(int l=0; l<8; l++){ // 8 = longueur du train, on peut la changer
        SDL_Rect rect = {1190+i*2-j*260-(15-j)*116+l*146+coord*50,-105-i-(15-j)*74+l*72+coord*25, 288, 432};
        SDL_RenderCopy(renderer, texture_wagon, NULL, &rect);
    }
}

void removeTexture(SDL_Texture* texture){
    if(texture != NULL){
        SDL_DestroyTexture(texture);
    }
}

// action = 1 si poulet bouge
int* afficherPoulet(SDL_Renderer * renderer, int offsetX, int orientationPoulet, int delais, SDL_Texture* spriteTexture, SDL_Rect cuisse_rect, int action){
    int* tab = malloc(sizeof(int)*3);
    if(action == 0){
        SDL_Rect spriteRect = {.x = offsetX*SPRITEWIDTH, .y = orientationPoulet*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, spriteTexture, &spriteRect, &cuisse_rect);
    }
    else{
        SDL_Rect spriteRect = {.x = offsetX*SPRITEWIDTH, .y = (4+orientationPoulet)*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        SDL_RenderCopy(renderer, spriteTexture, &spriteRect, &cuisse_rect);
    }
    tab[0] = delais;
    tab[1] = offsetX;
    tab[2] = 0;
    return tab;
}

int afficherPouletIA(SDL_Renderer* renderer, int i, int j, int k, bool* tabPiece, int delais, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8){
    if(list_IA != NULL){
        Poulet* pouletATraiter;
        SDL_Texture* textureIA;
        if(spriteTextureIA1 != NULL){
            textureIA = spriteTextureIA1;
        }
        for(int l=0; l<nb_IA; l++){
            pouletATraiter = *(list_IA+l);
            if(pouletATraiter != NULL){
                if(pouletATraiter->y == j){
                    if(pouletATraiter->tile == k){
                        if(tabPiece!=NULL){
                            if(*(tabPiece+k)){
                                coin ++;
                                *(tabPiece+k)=false;
                            }
                        }
                        switch (num_IA[l])
                        {
                        case 0:
                            if(spriteTextureIA1 != NULL){
                                textureIA = spriteTextureIA1;
                            }
                            break;
                        case 1:
                            if(spriteTextureIA2 != NULL){
                                textureIA = spriteTextureIA2;
                            }
                            break;
                        case 2:
                            if(spriteTextureIA3 != NULL){
                                textureIA = spriteTextureIA3;
                            }
                            break;
                        case 3:
                            if(spriteTextureIA4 != NULL){
                                textureIA = spriteTextureIA4;
                            }
                            break;
                        case 4:
                            if(spriteTextureIA5 != NULL){
                                textureIA = spriteTextureIA5;
                            }
                            break;
                        case 5:
                            if(spriteTextureIA6 != NULL){
                                textureIA = spriteTextureIA6;
                            }
                            break;
                        case 6:
                            if(spriteTextureIA7 != NULL){
                                textureIA = spriteTextureIA7;
                            }
                            break;
                        case 7:
                            if(spriteTextureIA8 != NULL){
                                textureIA = spriteTextureIA8;
                            }
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
    return coin;
}