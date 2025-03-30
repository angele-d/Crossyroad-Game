#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"

void printLane(Lane* lane){
    printf("type: %c | direction: %d | speed: %d | spacing: %d | lenObstacle: %d\n",
    lane->type, lane->direction,lane->speed,lane->spacing,lane->lenObstacle);
    printf("Coord: ");
    for(int i = 0; i < )
}

void printMap(Map* map){
    int nbLigne = 0;
    while(!emptyMap(map)){
        printf("Ligne %d:\n",nbLigne);
        printLigne(map->lane);
        map = map->next;
    }
}

int main(){
    Map* map = startMap();
    removeMap(map);
    return 0;
}

