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
    - Lilypad 1case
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
            pass = pass || (!obstacle[i]);
        }        
    }
    Lane* gen = createLane('p', true, 0., 0.,coin,obstacle);
    return gen;       
}

//LA FONCTION QUI SUIT EST SENSE ETRE CALL SEULEMENT SI IL N'Y A PAS DEJA EU DEUX RIVIERES
//D'AFFILE
Lane* genereRivière(Map* map,int score){
    Lane* Prev = map->lane;
    bool* coin = malloc(sizeof(bool)*LANELENGTH);
    bool* obstacle = malloc(sizeof(bool)*LANELENGTH);
    bool pass = false;
    if((Prev->type) == 'l'){
        for(int i = 0; i<LANELENGTH;i++){
            if((Prev->obstacle)[i] && !pass){
                obstacle[i] = true; //EN VRAI DES LILYPADS PAS SUR LES COTES SE SERAIT MIEUX MAIS FLLMMMM
                coin[i] = ((rand()%6) == 1);
                pass =true;
            }
            else{
                obstacle[i] = ((rand()%5));
                
            }
        }
    }
}