#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "structures.h"

bool emptyMap(Map* map){
    return ((map->lane == NULL) && (map->next == NULL));
}

bool emptyLane(Lane* lane){
    return (lane == NULL);
}

Coords* createCoords(float inter){
    Coords* c = malloc(sizeof(Coords));
    c->tab = malloc(sizeof(float)*15);
    int startpoint = rand()%150;
    int n;
    if(inter == 0){
        n = 10;
    }
    else{
        n = 150. / inter;
    }
    for(int i = 0; i < n; i++){
        c->tab[i] = fmod(startpoint + i*inter,150.);
    }
    for(int i = n; i<10;i++){
        c->tab[i] = -1. ;}
    return c;
}

void removeCoords(Coords* c){
    free(c->tab);
    free(c);
}

Lane* createLane(char type, bool direction, int speed, int spacing,int length, bool* coin, bool* obstacle){
    Lane* newlane = malloc(sizeof(Lane));
    newlane->type = type;
    newlane->direction = direction;
    newlane->speed = speed;
    newlane->spacing = spacing;
    newlane->lenObstacle= length;
    float inter = 3* spacing * 5 * 4 * length; // ? Cette formule sort de mon postérieur 
    newlane->c = createCoords(inter); // * createCoords est fait directement dans la fonction pas besoin de passer les coordonnées en paramètre.
    newlane->coin = coin;
    newlane->obstacle = obstacle;
    return newlane;
}

void removeLane(Lane* lane){
    free(lane->coin);
    free(lane->obstacle);
    removeCoords(lane->c);
    free(lane);
}

Map* createMap(void){
    Map* map = malloc(sizeof(Map));
    map->lane = NULL;
    map->next = NULL;
    return map;
}

/*
Derniere lane ajoutee = celle tout en haut
Donc Ajouter lane = mettre en tete
Retirer lane = parcours jusqu'au bout et supprimer derniere lane
*/
Map* addLaneToMap(Map* map, Lane* lane){
    if(map == NULL){
        map = malloc(sizeof(Map));
        map->lane = lane;
        map->next = NULL;
        return map;
    }
    else if(emptyMap(map)){
        map->lane = lane;
        return map;
    }
    else{
        Map* newMap = createMap();
        newMap->lane = lane;
        newMap->next = map;
        return newMap;
    }
}

int nbrLane(Map* map){
    int i = 0;
    if(emptyMap(map)){
        return 0;
    }
    while(map->next != NULL){
        i += 1;
        map =map->next;
    }
    return i+1;
}

void removeLaneFromMap(Map* map){
    if(emptyMap(map)){
        fprintf(stderr, "removeLaneFromMap: Map vide\n");
    }
    else if(map->next == NULL){ //1 lane
        removeLane(map->lane);
        map->lane =NULL;
    }
    else{ // +2 lanes
        while((map->next)->next != NULL){
            map = map->next;
        }
        removeLane(map->next->lane);
        free(map->next);
        map->next = NULL;    
          
    }
}


void removeMap(Map* map){
    while(map->next != NULL)
    {
        removeLaneFromMap(map);
    }
    if(!emptyMap(map)){
        removeLane(map->lane);
    }
    free(map);
}
