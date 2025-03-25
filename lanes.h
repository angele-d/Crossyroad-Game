#ifndef LANES_H
#define LANES_H
#include "structures.h"

Lane* generePrairie(Map* map,int score);
Lane* genereTrain(void);
void passageTrain(Lane* lane);
Lane* genereRivièreLylipad(Map* map,int score);

int speedProba(char laneType, int score);
int spacingProba(char laneType, int score);
char laneProba(int score);

Lane* genereRoute(Map* map, int score);
Lane* genereRondins(Map* map, int score);

void updateLane(Lane* l ,int time);
void updateMap(Map* map,int time);

Lane* starterLane();
Map* startMap();

#endif
