#ifndef STRUCTURE_H
#define STRUCTURE_H
#include <stdbool.h>

typedef struct lane{
char type; //p = prairie, t = train, l = riviere (lylipad), r = route, b = rondins (bois)
bool direction; //true = gauche->droite ; false = droite->gauche //Pas direction = true
int speed; //Vitesse obstacle
int spacing; //Espace entre chaque obstacle
int lenObstacle; //longueur de l'obstacle
float* coords;
bool* coin;
bool* obstacle;
int timer;
} Lane;

typedef struct map{
Lane* lane;
struct map* next;
} Map;

//EMPTY
bool emptyMap(Map* map);
bool emptyLane(Lane* lane);

//CREATE
float* createCoords(float inter);
Lane* createLane(char type, bool direction, int speed, int spacing,int length, bool* coin, bool* obstacle);
Map* createMap(void);

//OTHERS
Map* addLaneToMap(Map* map, Lane* lane);
int nbrLane(Map* map);

//REMOVE
void removeLane(Lane* lane);
void removeLaneFromMap(Map* map);
void removeMap(Map* map);

//PRINT
void printLane(Lane* lane);
void printMap(Map* map);



#endif
