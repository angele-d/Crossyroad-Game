#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct coords{
float* tab; //Coord de l'avant de chaque vehicule 
} Coords;

typedef struct lane{
char* type;
bool direction;
float speed;
float spacing;
Coords* c;
bool* coin;
bool* obstacle;
} Lane;

typedef struct map{
Lane* lane;
struct map* next;
} Map;

bool emptyMap(Map* map){
    return (map == NULL);
}

Coords* createCoords(){
    Coords* c = malloc(sizeof(Coords));
    c->tab = malloc(sizeof(float)*10);
    for(int i = 0; i < 10; i++){
        c->tab[i] = -1.;
    }
    return c;
}

void removeCoords(Coords* c){
    free(c);
}

Lane* createLane(char* type, bool direction, float speed, float spacing, bool* coin, bool* obstacle){
    Lane* newlane = malloc(sizeof(Lane));
    newlane->type = type;
    newlane->direction = direction;
    newlane->speed = speed;
    newlane->spacing = spacing;
    newlane->c = createCoords();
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



int main(){
    Coords* c = createCoords();
    removeCoords(c);
    return 0;
}