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
} Lane;

typedef struct map{
Lane* lane;
struct map* next;
} Map;

bool emptyMap(Map* map);
bool emptyLane(Lane* lane);
float* createCoords(float inter);
Lane* createLane(char type, bool direction, int speed, int spacing,int length, bool* coin, bool* obstacle);
void removeLane(Lane* lane);
Map* createMap(void);
void removeMap(Map* map);
Map* addLaneToMap(Map* map, Lane* lane);
void removeLaneFromMap(Map* map);
int nbrLane(Map* map);


#endif
