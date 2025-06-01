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
Lane* genereRivièreLylipad(Map* map);

int speedProba(char laneType);
int spacingProba(char laneType);
int lenObstacleProba();
char laneProba(Map* map);

Lane* genereRoute(Map* map);
Lane* genereRondins(Map* map);

int getFirstVide(float* tab);
int getPlusPetit(float* tab);
int getPlusGrand(float* tab);

void updateLane(Lane* l ,int time);
void updateMap(Map* map,int time);

bool* reverseObstacle(bool* tabBool);
void coordsToObstacle(Lane* lane);
Lane* laneY(Map* map,int y);
Map* mapY(Map* map,int y);
bool* tabBoolCopy(bool* tab);
int* tabIntCopy(int* tab);
float* tabFloatCopy(float* tab);
Map* mapCopy(Map* map);

void avancement(Map* map);
Lane* starterLane(void);
Map* startMap(int nbLanesPerMap);
Map* fond_defil(Map* map, int score);

#endif
