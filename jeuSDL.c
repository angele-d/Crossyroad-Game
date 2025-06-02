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

int lanesSdlRondins(SDL_Renderer* renderer, int i, int j, int r, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, SDL_Texture* texture_rondin1, SDL_Texture* texture_rondin2, SDL_Texture* texture_rondin3, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8){
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = genereRect(i, j, 0, k);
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
            if(!lane->direction){
                r=r*(-1);
            }
            SDL_Rect cuisse_rect = genereRect(i, j, r*lane->speed, k);
            delais = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            break;
        }
        afficherPouletIA(renderer, i, j, k, NULL, delais, 0, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
    }
    return delais;
}

int lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int offsetXD, int offsetYD, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8){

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
                SDL_Rect cuisse_rect = genereRect(i, j, 0, k);
                delais = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            }
        }
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
        afficherPouletIA(renderer, i, j, k, tabPiece, delais, coin, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
    }
    return delais;
}

int laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8){
    bool* obstacles = lane->obstacle;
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
                SDL_Rect cuisse_rect = genereRect(i, j, 0, k);
                delais = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            }
        }
        afficherPouletIA(renderer, i, j, k, tabPiece, delais, coin, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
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

int laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int* tabVisu, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8){
    int offsetXD = 0;
    int offsetYD = 0;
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
                SDL_Rect cuisse_rect = genereRect(i, j, 0, k);
                delais = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            }
        }
        afficherPouletIA(renderer, i, j, k, tabPiece, delais, coin, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return delais;
}

int laneSdlTrain(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA, SDL_Texture* spriteTextureIA1, SDL_Texture* spriteTextureIA2, SDL_Texture* spriteTextureIA3, SDL_Texture* spriteTextureIA4, SDL_Texture* spriteTextureIA5, SDL_Texture* spriteTextureIA6, SDL_Texture* spriteTextureIA7, SDL_Texture* spriteTextureIA8){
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
                SDL_Rect cuisse_rect = genereRect(i, j, 0, k);
                delais = afficherPoulet(renderer, offsetX, orientationPoulet, delais, spriteTexture, cuisse_rect);
            }
        }
        afficherPouletIA(renderer, i, j, k, tabPiece, delais, coin, list_IA, nb_IA, num_IA, spriteTextureIA1, spriteTextureIA2, spriteTextureIA3, spriteTextureIA4, spriteTextureIA5, spriteTextureIA6, spriteTextureIA7, spriteTextureIA8);
        if( *(tabPiece +k)){
            SDL_RenderCopy(renderer, texture_piece, NULL, &rect);
        }
    }
    return delais;
}

SDL_Rect genereRect(int i, int j, int r, int k){
    SDL_Rect rect = {r*2+2250+i*2-j*260-(15-j)*116+k*144,r+350-i-(15-j)*72+k*72,360,540};
    return rect;
}

//{-153*(lane->lenObstacle-1)+2250+i*2-j*260-(15-j)*116+*(lane->coords+k)*144, 350-i-(15-j)*72+*(lane->coords+k)*72, 306+153*(lane->lenObstacle-1), 459}

//  avant de faire avec lane->obstacle :    SDL_Rect rect = {400-38+2250-153*(lane->lenObstacle-1)+i*2-j*260-(15-j)*116+*(lane->coords+l)*18,200+19+350-i-(15-j)*72+*(lane->coords+l)*9,306+153*(lane->lenObstacle-1),459};

//  premier test avec obstacle qui marche pas : SDL_Rect rect = {-400+2500-153*(lane->lenObstacle-1)+i*2-j*260-(15-j)*116+k*144,200-i-(15-j)*72+k*72,306+153*(lane->lenObstacle-1),459};
/*
for(int k=0; k<15; k++){
        if(*(lane->coords+k)!= -1){ //si il y a un obstacle (ie on a ses coordonnées)
            SDL_Rect rect = {-153*(lane->lenObstacle-1)+2250+i*2-j*260-(15-j)*116+k*144, 350-i-(15-j)*72+k*72, 306+153*(lane->lenObstacle-1), 459};
            SDL_RenderCopy(renderer, texture_voiture, NULL, &rect);         
        }
    }
*/
void genereSdlVoiture(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_voiture, int i, int j){
    int positionDebut = 0;
    int numObstacle = 0;
    /*while(positionDebut<15 && positionDebut>=0 && *(lane->coords+positionDebut) == -1){
        positionDebut ++;
    }*/
    //printf("positionDebut: %d\n", positionDebut);
    //printf("coords: %f\n", *(lane->coords+positionDebut));
    printf("===== Lane =====\n");
    printf("Type         : %c\n", lane->type);
    printf("Direction    : %s\n", lane->direction ? "gauche -> droite" : "droite -> gauche");
    printf("Speed        : %d\n", lane->speed);
    printf("Spacing      : %d\n", lane->spacing);
    printf("lenObstacle  : %d\n", lane->lenObstacle);
    printf("Timer        : %d\n", lane->timer);

    if (texture_voiture == NULL) {
        printf("Erreur : texture_voiture est NULL\n");
    }
    printf("Coords       : ");
    for(int k=0; k<15; k++){
        printf("%.2f ", lane->coords[k]);
        if(*(lane->coords+k) != -1){
                //si on a une coordonnée plus petite
            positionDebut=k;
        
            if(positionDebut < 15){
                if(lane->lenObstacle==3){
                    SDL_Rect rect = {250-200-60*(lane->lenObstacle-1)-153*(lane->lenObstacle-1)+2250+i*2-j*260-(15-j)*116+numObstacle*(lane->lenObstacle + lane->spacing)*144 + 144* *(lane->coords+positionDebut)-(306+153*(lane->lenObstacle-1)), 350-i-(15-j)*72+numObstacle*(lane->lenObstacle + lane->spacing)*72+72*(*(lane->coords+positionDebut))+100+30*(lane->lenObstacle-1)-125, 306+153*(lane->lenObstacle-1), 459};
                    SDL_RenderCopy(renderer, texture_voiture, NULL, &rect);
                }
                else{
                    if(lane->lenObstacle==2){
                        SDL_Rect rect = {250-200-60*(lane->lenObstacle-1)-153*(lane->lenObstacle-1)+2250+i*2-j*260-(15-j)*116+numObstacle*(lane->lenObstacle + lane->spacing)*144 + 144* *(lane->coords+positionDebut)-2*(306+153*(lane->lenObstacle-1)), 350-i-(15-j)*72+numObstacle*(lane->lenObstacle + lane->spacing)*72+72*(*(lane->coords+positionDebut))+100+30*(lane->lenObstacle-1)-125, 306+153*(lane->lenObstacle-1), 459};
                        SDL_RenderCopy(renderer, texture_voiture, NULL, &rect);
                    }
                    else{
                        SDL_Rect rect = {-200-60*(lane->lenObstacle-1)-153*(lane->lenObstacle-1)+2250+i*2-j*260-(15-j)*116+numObstacle*(lane->lenObstacle + lane->spacing)*144 + 144* *(lane->coords+positionDebut)+(306+153*(lane->lenObstacle-1)), 350-i-(15-j)*72+numObstacle*(lane->lenObstacle + lane->spacing)*72+72*(*(lane->coords+positionDebut))+100+30*(lane->lenObstacle-1), 306+153*(lane->lenObstacle-1), 459};
                        SDL_RenderCopy(renderer, texture_voiture, NULL, &rect);
                    }
                }
                numObstacle++;
            }            
        }
    }
}

//for(int l=0; l < 15; l++){ // on regarde à chaque fois si il y a un obstacle mouvant et on récupère ses coordonnées
  //      SDL_Rect rect = {-180+2250-180*(lane->lenObstacle-1)+i*2-j*260-(15-j)*116+*(lane->coords+l)*16,-90+350-i-(15-j)*72+*(lane->coords+l)*8,360+180*(lane->lenObstacle-1),540};
    //    SDL_RenderCopy(renderer, texture_rondin, NULL, &rect); 
    //}

void genereSdlRondin(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_rondin, int i, int j){
    /*for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {-153*(lane->lenObstacle-1)+2250+i*2-j*260-(15-j)*116+*(lane->coords+k)*144, 350-i-(15-j)*72+*(lane->coords+k)*72, 306+153*(lane->lenObstacle-1), 459};
        SDL_RenderCopy(renderer, texture_rondin, NULL, &rect); 
    }*/
   int limite = 0;
    int positionDebut = 0;
    int numObstacle = 0;
    while(*(lane->coords+positionDebut) == -1 && positionDebut>=0 && positionDebut<15){
        positionDebut ++;
    }
    if(positionDebut != 15){
        limite=positionDebut;
        while(limite<15){
            if(lane->lenObstacle==2){
                SDL_Rect rect = {-90-200-60*(lane->lenObstacle-1)-153*(lane->lenObstacle-1)+2250+i*2-j*260-(15-j)*116+*(lane->coords+positionDebut)*144+numObstacle*(lane->lenObstacle + lane->spacing)*144+(306+306*(lane->lenObstacle-1)), 350-i-(15-j)*72+numObstacle*(lane->lenObstacle + lane->spacing)*72+72*(*(lane->coords+positionDebut))+100+30*(lane->lenObstacle-1)+45, 306+153*(lane->lenObstacle-1), 459};
                SDL_RenderCopy(renderer, texture_rondin, NULL, &rect);
            }
            else{
                if(lane->lenObstacle==3){
                    SDL_Rect rect = {-50-200-60*(lane->lenObstacle-1)-153*(lane->lenObstacle-1)+2250+i*2-j*260-(15-j)*116+*(lane->coords+positionDebut)*144+numObstacle*(lane->lenObstacle + lane->spacing)*144+(306+153*(lane->lenObstacle-1)), 350-i-(15-j)*72+numObstacle*(lane->lenObstacle + lane->spacing)*72+72*(*(lane->coords+positionDebut))+100+30*(lane->lenObstacle-1)+25, 306+153*(lane->lenObstacle-1), 459};
                    SDL_RenderCopy(renderer, texture_rondin, NULL, &rect);
                }
                else{
                    SDL_Rect rect = {-200+2250+i*2-j*260-(15-j)*116+*(lane->coords+positionDebut)*144+numObstacle*(lane->lenObstacle + lane->spacing)*144+306, 350-i-(15-j)*72+numObstacle*(lane->lenObstacle + lane->spacing)*72+72*(*(lane->coords+positionDebut))+100, 306+153*(lane->lenObstacle-1), 459};
                    SDL_RenderCopy(renderer, texture_rondin, NULL, &rect);
                }
            }
            numObstacle++;
            limite = limite + lane->lenObstacle + lane->spacing;
        }
    }
}

void genereSdlTrain(SDL_Renderer* renderer, SDL_Texture* texture_wagon, int i, int j, int coord){
    for(int l=0; l<8; l++){ // 8 = longueur du train, on peut la changer
        SDL_Rect rect = {1190+i*2-j*260-(15-j)*116+l*146+coord*40,-105-i-(15-j)*74+l*72+coord*20, 288, 432};
        SDL_RenderCopy(renderer, texture_wagon, NULL, &rect);
    }
}

void removeTexture(SDL_Texture* texture){
    if(texture != NULL){
        SDL_DestroyTexture(texture);
    }
}

int afficherPoulet(SDL_Renderer * renderer, int offsetX, int orientationPoulet, int delais, SDL_Texture* spriteTexture, SDL_Rect cuisse_rect){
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
                        SDL_Rect cuisse_rect = genereRect(i, j, 0, k);
                        delais = afficherPoulet(renderer, pouletATraiter->offset, pouletATraiter->orientation, delais, textureIA, cuisse_rect);
                    }
                }
            }
        }
    }
    return coin;
}