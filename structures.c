#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "structures.h"

// ----- EMPTY -----

bool emptyMap(Map* map){
    return ((map->lane == NULL) && (map->next == NULL));
}

bool emptyLane(Lane* lane){
    return (lane == NULL);
}

// ----- CREATE -----

float* createCoords(float intervalle){
    float* coords = malloc(sizeof(float)*15);
    int startpoint = rand()%150;
    int n;
    if(intervalle < 10.){
        n = 10;
    }
    else if(intervalle > 75.){
        n = 2;
    }
    else{
        n = 150. / ((int)intervalle%150) + 2;
    }
    for(int i = 0; i < n; i++){
        if ((startpoint + i*intervalle,150.) <= 150.){
            if(intervalle < 10.){
                coords[i] = fmod(startpoint + i*10.,150.);
            }
            else if(intervalle > 75.){
                coords[i] = fmod(startpoint + i*75.,150.);
            }
            else{
                coords[i] = fmod(startpoint + i*intervalle,150.);
            }
        }
        else{
            coords[i] = -1.;
        }
    }
    for(int i = n; i<15;i++){
        coords[i] = -1. ;}
    return coords;
}

Lane* createLane(char type, bool direction, int speed, int spacing,int length, bool* coin, bool* obstacle){
    Lane* newlane = malloc(sizeof(Lane));
    newlane->type = type;
    newlane->direction = direction;
    newlane->speed = speed;
    newlane->spacing = spacing;
    newlane->lenObstacle= length;
    float intervalle = 3* spacing * 3 * 3 * length; // ? Cette formule sort de mon postérieur 
    newlane->coords = createCoords(intervalle); // * createCoords est fait directement dans la fonction pas besoin de passer les coordonnées en paramètre.
    newlane->coin = coin;
    newlane->obstacle = obstacle;
    if(type == 't'){
        newlane->timer = rand()%10000;
    }
    else{
        newlane->timer = -1;
    }
    return newlane;
}

Map* createMap(void){
    Map* map = malloc(sizeof(Map));
    map->lane = NULL;
    map->next = NULL;
    return map;
}

// ----- OTHERS -----

/*
Derniere lane ajoutee = celle tout en haut
Donc Ajouter lane = mettre en tete
Retirer lane = parcours jusqu'au bout et supprimer derniere lane
*/
Map* addLaneToMap(Map* map, Lane* lane){
    if (map != NULL && emptyMap(map)) {
        map->lane = lane;
        return map;
    }
    Map* new_map = createMap();
    new_map->lane = lane;
    new_map->next = map;
    return new_map;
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

// ----- REMOVE -----

void removeLane(Lane* lane){
    if(lane == NULL){
        free(lane);
        return;
    }
    free(lane->coin);
    free(lane->obstacle);
    free(lane->coords);
    free(lane);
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
    if(emptyMap(map)){
        free(map);
        return;
    }
    while(map->next != NULL)
    {
        removeLaneFromMap(map);
    }
    if(map->lane != NULL){
        removeLane(map->lane);
    }
    free(map);
}

// ----- PRINT -----

void printLane(Lane* lane){
    printf("--------\n");
    if(lane == NULL){return;}
    printf("type: %c | direction: %d | speed: %d | spacing: %d | lenObstacle: %d\n",
    lane->type, lane->direction,lane->speed,lane->spacing,lane->lenObstacle);
    printf("Coord: %f",lane->coords[0]);
    for(int i = 1; i < 15; i++){printf("; %f",lane->coords[i]);}
    printf("\nCoin: %d",lane->coin[0]);
    for(int i = 1; i < 15; i++){printf("; %d",lane->coin[i]);}
    printf("\nObstacle: %d",lane->obstacle[0]);
    for(int i = 1; i < 15; i++){printf("; %d",lane->obstacle[i]);}
    printf("\n--------\n");
}

void printMap(Map* map){/*
    Lane 1 = Lane du haut (derniere ajoutee)*/
    if(emptyMap(map)){
        printf("Empty Map\n");
        return;
    }
    int nbLane = 1;
    while(map->next != NULL){
        printf("Lane %d:\n",nbLane);
        printLane(map->lane);
        map = map->next;
        nbLane += 1;
    }
    if(map->lane != NULL){
        printf("Lane %d:\n",nbLane);
        printLane(map->lane);
    }
}
