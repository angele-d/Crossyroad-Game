#ifndef STRUCTURE_H
#define STRUCTURE_H
#include <stdbool.h>

typedef struct coords{
float* tab; //Coord de l'avant de chaque vehicule 
} Coords;

typedef struct lane{
char type; //p = prairie,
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

bool emptyMap(Map* map);
bool emptyLane(Lane* lane);
Coords* createCoords();
void removeCoords(Coords* c);
Lane* createLane(char type, bool direction, float speed, float spacing, bool* coin, bool* obstacle);
void removeLane(Lane* lane);
Map* createMap();
void removeMap(Map* map);
Map* addLaneToMap(Map* map, Lane* lane);
void removeLaneFromMap(Map* map);


#endif