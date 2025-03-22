#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "structures.h"

bool emptyMap(Map* map){
    return (map->lane == NULL && map->next == NULL);
}

bool emptyLane(Lane* lane){
    return (lane == NULL);
}

Coords* createCoords(void){
    Coords* c = malloc(sizeof(Coords));
    c->tab = malloc(sizeof(float)*10);
    for(int i = 0; i < 10; i++){
        c->tab[i] = -1.;
    }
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
    newlane->c = createCoords(); //createCoords est fait directement dans la fonction pas besoin de passer les coordonnées en paramètre.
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

void removeMap(Map* map){
    while(map->next != NULL)
    {
        Map* temp = map;
        removeLane(map->lane);
        map = map->next;
        free(temp);
    }
    removeLane(map->lane);
    free(map);
}

/*
Derniere lane ajoutee = celle tout en haut
Donc Ajouter lane = mettre en tete
Retirer lane = parcours jusqu'au bout et supprimer derniere lane
*/
Map* addLaneToMap(Map* map, Lane* lane){
    if(emptyMap(map) || map == NULL){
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

Map* removeLaneFromMap(Map* map){
    if(emptyMap(map)){
        fprintf(stderr, "removeLaneFromMap: Map vide\n");
    }
    if(map->next == NULL){ //1 lane
        removeMap(map);
        Map *map = createMap();
    }
    else{ // +2 lanes
        while((map->next)->next != NULL){
            map = map->next;
        }
        Map* lastMap = map->next;
        map->next = NULL;    
        free(lastMap);  
    }
    return map;
}
