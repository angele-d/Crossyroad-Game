#include <endian.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "structures.h"
#include "lanes.h"
#include "poulet.h"


Poulet * createPoulet(Lane* lane){
    Poulet* p = malloc(sizeof(Poulet));
    p->pos = 7;
    p->lane = lane;
    p->alive = true;
    return p;
}

void check_if_is_dead(Poulet* poulet){ // ! To be called at each game update
    lane = p->lane;
    if(p->pos < 30 || p->pos > 110){
        poulet->alive = false;
    }
    if(lane->type == 'r'){
        //Fill with logic for collision with cars.
    }
}
void kill_Poulet(Poulet* poulet)(Poulet* poulet){
    poulet->alive = false;
}
void move_left(Poulet* poulet);
void move_right(Poulet* poulet);
void move_up(Poulet* poulet, Lane * lane_up); //Also Move time_went_back to 0
void move_down(Poulet* poulet, Lane * lane_down); //Also time_went_back ++
