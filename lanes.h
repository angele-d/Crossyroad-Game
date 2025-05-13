#ifndef LANES_H
#define LANES_H
#include "structures.h"

#define LANELENGTH 9
#define VIEWLENGTH 15
#define NbLanesPerMap 15 //Nb de lanes à chaque fois dans la map
#define IndiceInLane(i) (3<=i && i<=11) //Utile pour spawn coin
#define FreqSpawnCoin (2*LANELENGTH)
#define VitesseA 1
#define VitesseB 2
#define VitesseC 3
#define SpacingA 1
#define SpacingB 2
#define SpacingC 3
#define BETWEEN(x,inf,sup) (inf <= x && x <= sup)

Lane* generePrairie(Map* map,int score);
Lane* genereTrain(void);
void passageTrain(Lane* lane);
Lane* genereRivièreLylipad(Map* map,int score);

int speedProba(char laneType, int score);
int spacingProba(char laneType, int score);
int lenObstacleProba(int score);
char laneProba(Map* map, int score);

Lane* genereRoute(Map* map, int score);
Lane* genereRondins(Map* map, int score);

void updateLane(Lane* l ,int time);
void updateMap(Map* map,int time);

void coordsToObstacle(Lane* lane);
Lane* laneY(Map* map,int y);
Map* mapY(Map* map,int y);

void avancement(Map* map);
Lane* starterLane(void);
Map* startMap(int nb);
Map* fond_defil(Map* map, int score);

#endif

