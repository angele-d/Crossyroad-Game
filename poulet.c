#include <endian.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "structures.h"
#include "lanes.h"
#include "poulet.h"

// Créer un nouveau poulet
Poulet * createPoulet(Lane* lane){
    Poulet* p = malloc(sizeof(Poulet));
    p->tile = 7;
    p->pos = 70.;
    p->lane = lane;
    p->alive = true;
    p->offset = 0;
    p->orientation = 1;
    p->y = 10;
    return p;
}

// Supprime le poulet
void destroyPoulet(Poulet* p){
    free(p);
}

// Vérifie si le poulet est mort après une mise à jour du jeu
void check_if_is_dead(Poulet* poulet){ // A appeler après chaque mise à jour du jeu
    Lane* lane = poulet->lane;
    // Vérifie si le poulet est sorti à droite ou à gauche de la map (il ne peut sortir qu'à cause d'un rondin)
    if(poulet->pos < 30 || poulet->pos > 110){
        kill_Poulet(poulet);
    }
    if(poulet->time_went_back >3){
        kill_Poulet(poulet);
    }
    // Vérifie que le poulet n'est pas en dessous d'une voiture
    if(lane->type == 'r'){
        float* tab = lane->coords;
        int len = lane->lenObstacle;
        for(int i = 0; i< 15; i++){
            if(tab[i] != -1.){
                // Si représentation change en fonction du sens de la voiture
                if(lane->direction){
                    // Vérifie s'il y a une collision poulet/voiture
                    if(poulet->pos < tab[i] && poulet->pos > (tab[i] -10*len)){
                        kill_Poulet(poulet);
                    }
                }
                else{
                    if(poulet->pos > tab[i] && poulet->pos < (tab[i] -10*len)){
                    kill_Poulet(poulet);
                    }                
                }
            }
        }
    }
    // Vérifie que le poulet ne saute pas dans l'eau en ratant un rondin
    else if(lane->type== 'b'){
        float* tab = lane->coords;
        int len = lane->lenObstacle;
        int mort = 0;
        for(int i = 0; i< 15; i++){
            if(tab[i] != -1.){
                // Si représentation change en fonction du sens du rondin
                if(lane->direction){
                // Regarde si il existe un rondin où le poulet est dessus
                    if(poulet->pos < tab[i] && poulet->pos > (tab[i] -10*len)){
                        mort=1;
                    }
                }
                else{
                    if(poulet->pos > tab[i] && poulet->pos < (tab[i] -10*len)){
                        mort=1;
                    }
                }
                
            }
        }
        // S'il n'y a pas de rondins
        if(mort==0){
            kill_Poulet(poulet);
        }
    }
    // Vérifie que le poulet va sur un lilypad et pas dans l'eau
    else if(lane->type == 'l'){
        bool* obstacle = lane->obstacle;
        if(!obstacle[poulet->tile]){
            kill_Poulet(poulet);
        }
    }
    // Vérifie que le poulet ne se prend pas un train
    else if(lane->type == 't'){
        if(lane->coords[0] >= 0.){
            kill_Poulet(poulet);
        }
    }
}


// Met à jour la position du poulet au niveau de la tile et aussi de la coordonnée
void update_pos_Poulet(Poulet* poulet, int time){ // A appeler après chaque mise à jour du jeu
    Lane * l = poulet->lane;
    if(l->coin[poulet->tile]){
        l->coin[poulet->tile] = false;
    }
    // Le poulet se déplace sur le rondin
    if(l->type == 'b'){
        if(l->direction){
            poulet->pos = poulet->pos + (l->speed) * 0.001 * time;
        }
        else{
            poulet->pos = poulet->pos - (l->speed) * 0.001 * time;
        }
    }
    // Donne la position du poulet notamment quand il quitte une lane de type 'b'
    else{
        poulet->pos = poulet->tile * 10;
    }
    // Met à jour la tile à cause des rondins
    poulet->tile = poulet->pos/10;
}

// Le poulet est mort
void kill_Poulet(Poulet* poulet){
    poulet->alive = false;
}

// Vérifie si le poulet peut aller à gauche
bool move_left(Poulet* poulet){
    if(poulet->tile > 3){
        if(!((poulet->lane)->type == 'p' && ((poulet->lane)->obstacle)[(poulet->tile)-1])){
            poulet->tile= poulet->tile -1;
            poulet->pos = poulet->pos -10;
            poulet->orientation = 2;
            return true;
        }
        return false;
    }
    else{
        return false;
    }
}

// Vérifie si le poulet peut aller à droite
bool move_right(Poulet* poulet){
    if(poulet->tile < 11){
        if(!((poulet->lane)->type == 'p' && ((poulet->lane)->obstacle)[(poulet->tile)+1])){
            poulet->tile= poulet->tile +1;
            poulet->pos = poulet->pos +10;
            poulet->orientation = 3;
            return true;
        }
        return false;
    }
    else{
        return false;
    }
}

// Vérifie si le poulet peut aller en haut
bool move_up(Poulet* poulet, Lane * lane_up){
    if(!(lane_up->obstacle[poulet->tile] && lane_up->type == 'p')){
        poulet->lane = lane_up;
        poulet->y = poulet->y +1;
        poulet->orientation = 1;
        if(poulet->time_went_back >0){
            poulet->time_went_back = poulet->time_went_back -1; 
        }
        return true;
    }
    else{
        return false;
    }
}

// Vérifie si le poulet peut aller en bas
bool move_down(Poulet* poulet, Lane * lane_down){
    if(!(lane_down->obstacle[poulet->tile] && lane_down->type == 'p')){
        poulet->lane = lane_down;
        poulet->y = poulet->y -1;
        poulet->orientation = 0;
        if(poulet->time_went_back < NbLanesPerMap-1){
            poulet->time_went_back = poulet->time_went_back + 1;
        }
        return true;
    }
    else{
        return false;
    }
}
