#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#define LANELENGTH 9

/* Lanes différentes:
- prairie
    - arbre
- route
    - voiture 1case
    - camion 2cases
- train
    - 3cases ultra rapide
- riviere
    - rocher 1case
    - bout de bois 2à3cases
*/

Lane* generePrairie(Map* map,int score){
    Lane* Prev=map->lane;
    Lane* SPrev= (map->next)->lane;
    bool* coin = malloc((sizeof(bool))*LANELENGTH);
    bool* obstacle = malloc(sizeof(bool)*LANELENGTH);
    if ((Prev->type) == 'p'){
        if ((SPrev->type)=='p'){
            for(int i = 0;i<LANELENGTH;i++){
                coin[i] = (rand()%(3*LANELENGTH) == 1);
                obstacle[i] = false;                
            }
        }
        else{
            bool pass = false;
            for(int i; i<LANELENGTH;i++){
                obstacle[i] = (rand()%(LANELENGTH - (score/300))) == 1;
                coin[i] = ((rand()%(3*LANELENGTH) == 1) && !obstacle[i]);
                pass = pass || (!obstacle[i] && !((Prev->obstacle)[i]));
            }
            while(!pass){
            int way = (rand()%LANELENGTH);
            coin[way] = (rand()%(3*LANELENGTH) == 1);
            obstacle[way] = false;
            pass = pass || (!obstacle[way] && !((Prev->obstacle)[way]));
            }
        }
    }
    else{
        bool pass = false;
        for(int i; i<LANELENGTH;i++){
            obstacle[i] = (rand()%(LANELENGTH - (score/300))) == 1;
            coin[i] = ((rand()%(3*LANELENGTH) == 1) && !obstacle[i]);
            pass = pass || (!obstacle[i] && !((Prev->obstacle)[i]));
        }
        if(!pass){
        int way = (rand()%LANELENGTH);
        coin[way] = (rand()%(3*LANELENGTH) == 1);
        obstacle[way] = false;
        }        
    }
    Lane* gen = createLane('p', true, 0., 0.,coin,obstacle);
    return gen;       
}