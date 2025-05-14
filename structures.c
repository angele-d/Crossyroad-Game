#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "structures.h"

// ----- EMPTY -----

// Regarde si la map est vide
bool emptyMap(Map* map){
    return ((map == NULL)||((map->lane == NULL) && (map->next == NULL)));
}

// Regarde si la lane est vide
bool emptyLane(Lane* lane){
    return (lane == NULL);
}

// ----- CREATE -----

// Créer les coordonnées pour les rondins et les voitures
float* createCoords(float intervalle){
    float* coords = malloc(sizeof(float)*15);
    int startpoint = rand()%10;
    int n = 10;
    for(int i = 0; i < n; i++){
        // intervalle étant la taille d'un rondin plus l'espacement entre deux rondins (de même pour les voitures)
        if (startpoint + i*intervalle < 150.){
            coords[i] = startpoint + i*intervalle;
        }
        else{
            coords[i] = -1.;
        }
    }
    for(int i = n; i<15;i++){
        coords[i] = -1. ;}
    return coords;
}

// Créer une nouvelle lane
Lane* createLane(char type, bool direction, int speed, int spacing,int length, bool* coin, bool* obstacle){
    Lane* newlane = malloc(sizeof(Lane));
    newlane->type = type;
    newlane->direction = direction;
    newlane->speed = speed;
    newlane->spacing = spacing;
    newlane->lenObstacle= length;
    float intervalle = 10 * (spacing + length);
    newlane->coords = createCoords(intervalle);
    newlane->coin = coin;
    newlane->obstacle = obstacle;
    // Donne un temps d'attente aléatoire pour le début avant le passage du premier train
    if(type == 't'){
        newlane->timer = rand()%10000;
        newlane->coords[0] = -1.;

    }
    else{
        newlane->timer = -1;
    }
    return newlane;
}

// Créer une map vide
Map* createMap(void){
    Map* map = malloc(sizeof(Map));
    map->lane = NULL;
    map->next = NULL;
    return map;
}

// ----- OTHERS -----

/*
Dernière lane ajoutée = celle tout en haut
Ajouter lane = celle en tete
Retirer lane = parcours jusqu'au bout et supprimer dernière lane
*/

// Ajoute une lane au début de la map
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

// ----- REMOVE -----

// Supprime une lane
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

// Supprime la lane en queue de la map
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

// Supprime la map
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

// Affiche une lane, utile pour les tests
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

// Affiche la map, utile pour les tests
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
