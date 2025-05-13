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
    p->tile = 7;
    p->pos = 70.;
    p->lane = lane;
    p->alive = true;
    return p;
}

void destroyPoulet(Poulet* p){
    free(p);
}

void check_if_is_dead(Poulet* poulet){ // ! To be called at each game update
    Lane* lane = poulet->lane;
    if(poulet->pos < 30 || poulet->pos > 110){
        kill_Poulet(poulet);
    }
    if(poulet->time_went_back >3){
        kill_Poulet(poulet);
    }
    if(lane->type == 'r'){
        bool* tab = lane->coords;
        int len = lane->lenObstacle;
        for(int i = 0; i< 15; i++){
            if(tab[i] != -1.){
                // Si représentation change en fonction du sens de la voiture
                //if(lane->direction){}
                //else{}
                if(poulet->pos < tab[i] && poulet->pos > (tab[i] -10*len)){ //check if there's a collision between the poulet and the player.
                    kill_Poulet(poulet);
                }
            }
        }
    }
    else if(lane->type== 'b'){
        bool* tab = lane->coords;
        int len = lane->lenObstacle;
        int mort = 0;
        for(int i = 0; i< 15; i++){
            if(tab[i] != -1.){
                if(poulet->pos < tab[i] && poulet->pos > (tab[i] -10*len)){ //check if there's a collision between the poulet and the player.
                    mort=1;
                }
            }
        }
        if(mort==0){
            kill_Poulet(poulet);
        }
    }
    else if(lane->type == 'l'){
        bool* obstacle = lane->obstacle;
        if(!obstacle[poulet->tile]){
            kill_Poulet(poulet);
        }
    }
    else if(lane->type == 't'){
        if(lane->coords[0] >= 0.){
            kill_Poulet(poulet);
        }
    }
}

void update_pos_Poulet(Poulet* poulet, int time){ //!To call each time to avoid snapping issues.
    Lane * l = poulet->lane;
    if(l->type == 'b'){
        if(l->direction){
            poulet->pos = poulet->pos + (l->speed) * 0.001 * time;
        }
        else{
            poulet->pos = poulet->pos - (l->speed) * 0.001 * time;
        }
    }
    else{
        poulet->pos = poulet->tile * 10; //Snap the position when the poulet quits a 'b' lane
    }
    poulet->tile = poulet->pos/10; //Calculate the tile of poulet after the update;
}

void kill_Poulet(Poulet* poulet){
    poulet->alive = false;
}

void move_left(Poulet* poulet){
    if(poulet->tile > 3){
        if(!((poulet->lane)->type == 'p' && ((poulet->lane)->obstacle)[(poulet->tile)-1])){
            poulet->tile= poulet->tile -1;
            poulet->pos = poulet->pos -10;
        }
    }
}

void move_right(Poulet* poulet){
    if(poulet->tile < 11){
        if(!((poulet->lane)->type == 'p' && ((poulet->lane)->obstacle)[(poulet->tile)+1])){
            poulet->tile= poulet->tile +1;
            poulet->pos = poulet->pos +10;
        }
    }
}

void move_up(Poulet* poulet, Lane * lane_up){
    if(!(lane_up->obstacle[poulet->tile] && lane_up->type == 'p')){
        poulet->lane = lane_up;
        if(poulet->time_went_back >0){
            poulet->time_went_back = poulet->time_went_back -1; 
        }
    }
}

void move_down(Poulet* poulet, Lane * lane_down){
    if(!(lane_down->obstacle[poulet->tile] && lane_down->type == 'p')){
        poulet->lane = lane_down;
        if(poulet->time_went_back < NbLanesPerMap-1){
            poulet->time_went_back = poulet->time_went_back + 1;
        }
    }
}