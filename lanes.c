#include <endian.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "structures.h"
#define LANELENGTH 9
#define VIEWLENGTH 15
#define IndiceInLane(i) (3<=i && i<=11) //Utile pour spawn coin
#define FreqSpawnCoin (3*LANELENGTH)
#define VitesseA 1
#define VitesseB 2
#define VitesseC 3
#define SpacingA 1
#define SpacingB 2
#define SpacingC 3

/* Lanes différentes:
- prairie 'p'
    - arbre
- route 'r'
    - voiture 1case
    - camion 3cases
    3 vitesses : VitesseA, VitesseB, VitesseC
    3 spacings : SpacingA, SpacingB, SpacingC
- train 't'
    - 3cases ultra rapide
- riviere lylipad 'l' : 1case
- riviere bout de bois 'b' : 2+cases
    2 vitesse: VitesseA, VitesseB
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
            for(int i = 0; i<LANELENGTH;i++){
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
        for(int i = 0; i<LANELENGTH;i++){
            obstacle[i] = (rand()%(LANELENGTH - (score/300))) == 1;
            coin[i] = ((rand()%(FreqSpawnCoin) == 1) && !obstacle[i]);
            pass = pass || (!obstacle[i]);
        }        
    }
    Lane* gen = createLane('p', true, 0, 0,0,coin,obstacle);
    return gen;       
}

Lane* genereTrain(void){
    /*
    - Autant qu'on veut a la suite
    - On s'en fou de ce qu'il y a avant
    - Aura un timer aléatoire où faire un bruit de train puis
    2s après le faire passer
    */
    bool* coin = malloc((sizeof(bool))*VIEWLENGTH);
    bool* obstacle = malloc(sizeof(bool)*VIEWLENGTH);
    bool direction = (rand()%2 == 1);
    for(int i = 0; i < VIEWLENGTH; i++){
        coin[i] = (rand()%(FreqSpawnCoin) == 1 && IndiceInLane(i));
        obstacle[i] = false; //Pas d'obstacle si passe pas
    }
    Lane* gen = createLane('t',direction,10,10,0,coin,obstacle);
    return gen;
}

void passageTrain(Lane* lane){ //temps de passage = 800 millisecondes
    if(lane->direction){
        for(int i = 0; i < VIEWLENGTH; i++){
            //usleep(100*1000); //100 millisecondes
            if (0<=i && i<=2) {lane->obstacle[i] = true;} //Debut passage train
            else{
                lane->obstacle[i-3] = false;
                lane->obstacle[i] = true;
            }
        }
        for(int i = VIEWLENGTH-1-2; i < VIEWLENGTH; i++) //Fin passage train
        {
            //usleep(100*1000); //100 millisecondes
            lane->obstacle[i] = false;
        }
    }
    else{
        for(int i = VIEWLENGTH-1; i >= 0; i--){
            //usleep(100*1000); //100 millisecondes
            if (12<=i && i<=14) {lane->obstacle[i] = true;} //Debut passage train
            else{
                lane->obstacle[i+3] = false;
                lane->obstacle[i] = true;
            }
        }
        for(int i = 2; i >= 0; i--) //Fin passage train
        {
            //usleep(100*1000); //100 millisecondes
            lane->obstacle[i] = false;
        }
    }
}


// ! Ne pas call la fonction trois fois d'affilee
Lane* genereRivièreLylipad(Map* map,int score){
    Lane* Prev = map->lane;
    bool* coin = malloc(sizeof(bool)*LANELENGTH);
    bool* obstacle = malloc(sizeof(bool)*LANELENGTH);
    bool pass = false;
    if((Prev->type) == 'l'){
        for(int i = 0; i<LANELENGTH;i++){
            if((Prev->obstacle)[i] && !pass){
                obstacle[i] = true; // ? On devrait peut être rajouter le fait de ne pas avoir des lilypads trop sur le coté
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
    Lane* gen = createLane('l', true, 0, 0, 0,coin,obstacle);
    return gen;
}

// ! Ne prend pas en compte le score
int speedProba(char laneType, int score){
    int random;
    switch(laneType){
        case 'r': //route
            random = rand()%100+1;
            // Entre 1 et 20 -> VitesseA = 20%
            // Entre 21 et 70 -> VitesseB = 50%
            // Entre 71 et 100 -> VitesseC = 30%
            if(1 <= random && random <= 20){return VitesseA;} 
            if(21 <= random && random <= 70){return VitesseB;}
            else{return VitesseC;}
        case 'b': //rondins
            random = rand()%100+1;
            // Entre 1 et 20 -> VitesseA = 20%
            // Entre 21 et 70 -> VitesseB = 50%
            // Entre 71 et 100 -> VitesseC = 30%
            if(1 <= random && random <= 20){return VitesseA;} 
            if(21 <= random && random <= 70){return VitesseB;}
            else{return VitesseC;}
        default: //aucun des types precedents -> pas de vitesse a attribuer
            return 0;
    }
}

// ! Ne prend pas en compte le score
int spacingProba(char laneType, int score){
    int random;
    switch(laneType){
        case 'r': //route
            random = rand()%100+1;
            // Entre 1 et 20 -> VitesseA = 20%
            // Entre 21 et 70 -> VitesseB = 50%
            // Entre 71 et 100 -> VitesseC = 30%
            if(1 <= random && random <= 20){return SpacingA;} 
            if(21 <= random && random <= 70){return SpacingB;}
            else{return SpacingC;}
        case 'b': //rondins
            random = rand()%100+1;
            // Entre 1 et 20 -> VitesseA = 20%
            // Entre 21 et 70 -> VitesseB = 50%
            // Entre 71 et 100 -> VitesseC = 30%
            if(1 <= random && random <= 20){return SpacingA;} 
            if(21 <= random && random <= 70){return SpacingB;}
            else{return SpacingC;}
        default: //aucun des types precedents -> pas de vitesse a attribuer
            return 0;
    }
}

// ! Ne prend pas en compte le score 
Lane* genereRoute(Map* map, int score){
    /*
    - voiture 1case
    - camion 3cases
    3 vitesses : VitesseA, VitesseB, VitesseC
    3 spacings : SpacingA, SpacingB, SpacingC
    */
    Lane* previous = map->lane;
    Lane* bprevious = (map->next)->lane;
    bool direction = rand()%2;
    int lenObstacle = rand()%3+1;
    int speed = speedProba('r',score);
    int spacing = spacingProba('r',score);
    //On veut pas 3 lanes de meme param d'affile -> chgt de speed
    if((previous->type == 'r')&&(bprevious->type == 'r')){
        if(previous->direction == bprevious->direction && bprevious->direction == direction){
            if(previous->speed == bprevious->speed && bprevious->speed == speed){
                while(previous->speed == speed){
                    speed = speedProba('r',score);
                }
            }
        }
    }
    bool* coin = malloc((sizeof(bool))*VIEWLENGTH);
    for(int i = 0; i < VIEWLENGTH; i++){
        coin[i] = (rand()%(FreqSpawnCoin) == 1 && IndiceInLane(i));
    }

    return createLane('r',direction,speed,spacing,lenObstacle,coin,NULL);
}


// ! Ne prend pas en compte le score 
Lane* genereRondins(Map* map, int score){
    Lane* previous = map->lane;
    Lane* bprevious = (map->next)->lane;
    Lane* bbprevious = ((map->next)->next)->lane;
    bool direction = rand()%2;
    int lenObstacle = rand()%3+1;
    int speed = speedProba('b',score);
    int spacing = spacingProba('b',score);
    if((previous->type)=='b'){
        while(((previous->direction)==direction)&&((previous->speed)==speed)){
            if(rand()%2 == 0){
                speed = speedProba('b',score);
            }
            else{
                direction = rand()%2;
            }
        }
        if((bprevious->type == 'b') && (bbprevious->type = 'b')&& (previous->direction==direction)&&
        (bprevious->direction =direction)&&(bbprevious->direction =direction)){
            direction = !direction;    
        }
    }
    
    return createLane('b', direction, speed, spacing, lenObstacle, NULL, NULL);
}

void updateLane(Lane* l ,int time){
    float * tab = l->c;
    for(int i = 0;i<10;i++){
        if(tab[i] != -1.){
            if(l->direction){
                tab[i] = fmod((tab[i] + (l->speed) * 0.001 * time),150);// 
            }
            else{
                tab[i] = fmod((tab[i] - (l->speed) * 0.001 * time),150);
                }
        }
    }
}

void updateMap(Map* map,int time){
    while(map->next != NULL){
        if((map->lane)->type== 'r' || ((map->lane)->type) == 'b'){
            updateLane(map->lane,time);
        }
    }
}

