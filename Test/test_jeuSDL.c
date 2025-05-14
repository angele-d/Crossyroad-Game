#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include "../lanes.h"
#include "../jeuSDL.h"
#include "../structures.h"

int main(void){
    Map* map = startMap(15);
    TabVisu* tab = createVisu();
    /*
    int* nex = malloc(sizeof(int)*2);
    nex[0]=2;
    nex[1]=8;
    int* ne = malloc(sizeof(int)*2);
    ne[0]=5;
    ne[1]=3;
    tab->tab = nex;
    tab->next = createVisu();
    tab->next->tab = ne;
    */
    tab = genereTabVisuMap(map, tab);
    //tab = majTabVisu(tab, map->lane);
    removeTabVisu(tab);
    removeMap(map);
    return 0;
}

/*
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
}*/