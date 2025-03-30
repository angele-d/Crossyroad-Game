#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"

void printLane(Lane* lane){
    printf("type: %c | direction: %d | speed: %d | spacing: %d | lenObstacle: %d\n",
    lane->type, lane->direction,lane->speed,lane->spacing,lane->lenObstacle);
    printf("Coord: %f",lane->coords[0]);
    for(int i = 1; i < VIEWLENGTH; i++){printf("; %f",lane->coords[i]);}
    printf("\nCoin: %d",lane->coin[0]);
    for(int i = 1; i < VIEWLENGTH; i++){printf("; %d",lane->coin[i]);}
    printf("\nObstacle: %d",lane->obstacle[0]);
    for(int i = 1; i < VIEWLENGTH; i++){printf("; %d",lane->obstacle[i]);}
    printf("\n");
}

void printMap(Map* map){
    int nbLane = 1;
    while(!emptyMap(map)){
        printf("GOES HERE\n");
        printf("Lane %d:\n",nbLane);
        printLane(map->lane);
        map = map->next;
        nbLane += 1;
    }
}

int main(){
    Map* map = createMap();
    printMap(map);
    removeMap(map);
    return 0;
}

