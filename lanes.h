#ifndef LANES_H
#define LANES_H
#include "structures.h"

Lane* generePrairie(Map* map,int score);
Lane* genereTrain();
void passageTrain(Lane* lane);
Lane* genereRivièreLylipad(Map* map,int score);

#endif
