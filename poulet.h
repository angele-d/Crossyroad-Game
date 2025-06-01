#ifndef POULET_H
#define POULET_H
#include <endian.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "structures.h"
#include "lanes.h"

typedef struct poulet{
    Lane * lane; // Désigne la lane où se situe le poulet
    int y;
    int offset;
    int orientation;
    int tile; // Tile du poulet comprise entre 3 et 11
    float pos;// Coordonnée x du poulet comprise entre 30 et 110
    int time_went_back; // Compte le nombre de fois où le poulet est allé en arrière pour le tuer s'il va trop loin
    bool alive; // Vérifie si le poulet est en vie
} Poulet;

Poulet * createPoulet(Lane* lane);
void destroyPoulet(Poulet* p);
void check_if_is_dead(Poulet* poulet); // A appeler à chaque mise à jour pour vérifier si le poulet est mort
void update_pos_Poulet(Poulet* poulet, int time); // A appeler à chaque mise à jour pour mettre à jour la position du poulet surtout sur un rondin
void kill_Poulet(Poulet* poulet);
bool move_left(Poulet* poulet);
bool move_right(Poulet* poulet);
bool move_up(Poulet* poulet, Lane * lane_up); // Also Move time_went_back to 0
bool move_down(Poulet* poulet, Lane * lane_down); // Also time_went_back ++
#endif
