#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#define LANELENGTH 9
#define FreqSpawnCoin (3*LANELENGTH)

/* Lanes différentes:
- prairie 'p'
    - arbre
- route 
    - voiture 2case 'v'
    - camion 3cases 'c'
    - monoplace 1case 'm'
    3 vitesses pour chacun
    Espacement entre vehicules variables selon lanes
    Mini 4 cases
- train 't'
    - 3cases ultra rapide
- riviere 'l'
    - Lilypad 1case
    - bout de bois 2+cases
*/

Lane* generePrairie(Map* map,int score){
    Lane* Prev=map->lane;
    Lane* SPrev= (map->next)->lane;
    bool* coin = malloc((sizeof(bool))*LANELENGTH);
    bool* obstacle = malloc(sizeof(bool)*LANELENGTH);
    if ((Prev->type) == 'p'){
        if ((SPrev->type)=='p'){
            for(int i = 0;i<LANELENGTH;i++){
                coin[i] = (rand()%(FreqSpawnCoin) == 1);
                obstacle[i] = false;                
            }
        }
        else{
            bool pass = false;
            for(int i; i<LANELENGTH;i++){
                obstacle[i] = (rand()%(LANELENGTH - (score/300))) == 1;
                coin[i] = ((rand()%(FreqSpawnCoin) == 1) && !obstacle[i]);
                pass = pass || (!obstacle[i] && !((Prev->obstacle)[i]));
            }
            while(!pass){
                int way = (rand()%LANELENGTH);
                coin[way] = (rand()%(FreqSpawnCoin) == 1);
                obstacle[way] = false;
                pass = pass || (!obstacle[way] && !((Prev->obstacle)[way]));
            }
        }
    }
    else{
        bool pass = false;
        for(int i; i<LANELENGTH;i++){
            obstacle[i] = (rand()%(LANELENGTH - (score/300))) == 1;
            coin[i] = ((rand()%(FreqSpawnCoin) == 1) && !obstacle[i]);
            pass = pass || (!obstacle[i]);
        }        
    }
    Lane* gen = createLane('p', true, 0., 0.,coin,obstacle);
    return gen;       
}

Lane* genereTrain(){
    /*
    - Autant qu'on veut a la suite
    - On s'en fou de ce qu'il y a avant
    - Aura un timer aléatoire où faire un bruit de train puis
    2s après le faire passer
    */
    bool* coin = malloc((sizeof(bool))*LANELENGTH);
    bool* obstacle = malloc(sizeof(bool)*LANELENGTH);
    bool* direction = rand()%2 == 1;
    for(int i = 0; i < LANELENGTH; i++){
        coin[i] = (rand()%(FreqSpawnCoin) == 1);
        obstacle[i] = false; //Pas d'obstacle si passe pas
    }
    Lane* gen = createLane('t',direction,10.,10.,coin,obstacle);
    return gen;
}

void passageTrain(Lane* lane){ //temps de passage = 800 millisecondes
    if(lane->direction){
        for(int i = 0; i < 3; i++){//Init passage du train
            lane->obstacle[i] = true;
        }
        for(int i = 1; i < LANELENGTH-2; i++){//Deplacements successifs
            usleep(100*1000); //100 millisecondes
            lane->obstacle[i-1] = false;
            lane->obstacle[i+2] = true;
        }
        usleep(100*1000); //100 millisecondes
        for(int i = LANELENGTH-1; i >= 6; i--){//Supprime le train
            lane->obstacle[i] = false;
        }
    }
    else{
        for(int i = LANELENGTH-1; i >= 6; i--){//Init passage du train
            lane->obstacle[i] = true;
        }
        for(int i = LANELENGTH-2; i >= 2; i--){//Deplacements successifs
            usleep(100*1000); //100 millisecondes
            lane->obstacle[i+1] = false;
            lane->obstacle[i-2] = true;
        }
        usleep(100*1000); //100 millisecondes
        for(int i = 0; i < 3; i++){//Supprime le train
            lane->obstacle[i] = false;
        }
    }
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
                bool lily = ((rand()%5 ==4));
                obstacle[i] = lily;
                
            }
        }
    }
    else{
        for(int i = 0; i<LANELENGTH;i++){
                bool lily = ((rand()%5 ==5));
                obstacle[i] = lily;
                pass = pass || lily;              
            }
        if(!pass){
            obstacle[rand()%9] = true;
        }
    }
    Lane* gen = createLane('p', true, 0., 0.,coin,obstacle);
}

Lane* genereRoute(Map* map, int score){
    Lane* Prev = map->lane;
    bool* coin = malloc(sizeof(bool)*LANELENGTH);
    char* type = ['v,c,m'];
    char type_choisi = type[rand()%2] 
    if(Prev->type == 'v' || Prev->type == 'c' || Prev->type == 'm'){ //Disjonction de cas sur la route.


    }

}