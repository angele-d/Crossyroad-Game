#ifndef IA_H
#define IA_H
#include "lanes.h"
#include "poulet.h"
#define TEMPSREFLEXIONIA7 100
int* IA_1(Map* map,int xPoulet, int yPoulet);
int* IA_2(Map* map,int xPoulet, int yPoulet); 
int* IA_3(Map* map,int xPoulet, int yPoulet);
int* IA_4(Map* map,int xPoulet, int yPoulet);
int* IA_5(Map* map,int xPoulet, int yPoulet);
int* IA_6(Map* map,int xPoulet, int yPoulet);

int* IA_7(Map* map,int xPoulet, int yPoulet);
int* IA_8(Map* map,int xPoulet, int yPoulet);
int* update_IA(Poulet** liste_poulet, int* liste_IA, int len, Map* map);

#endif
