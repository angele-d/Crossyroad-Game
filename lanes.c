#include <endian.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "structures.h"
#include "lanes.h"

/* Lanes différentes:
- prairie 'p'
    - arbre
- route 'r'
    - voiture 1case
    - camion 3cases
    3 vitesses : VitesseA, VitesseB, VitesseC
    2 spacings : SpacingB, SpacingC
- train 't'
    - 3cases ultra rapide
- riviere lylipad 'l' : 1case
- riviere bout de bois 'b' : 2+cases
    3 vitesses: VitesseA, VitesseB, VitesseC
    2 spacings: SpacingA, SpacingB
*/

// Génère une lane prairie en fonction de la map
Lane* generePrairie(Map* map,int score){
    Lane* Prev=map->lane;
    Lane* SPrev= (map->next)->lane;
    bool* coin = malloc((sizeof(bool))*VIEWLENGTH);
    bool* obstacle = malloc(sizeof(bool)*VIEWLENGTH);
    if ((Prev->type) == 'p'){
        // Si les deux lanes précédentes étaient des prairies, pas d'arbres
        if ((SPrev->type)=='p'){
            for(int i = 0;i<VIEWLENGTH;i++){
                coin[i] = (rand()%(FreqSpawnCoin) == 1 && IndiceInLane(i));
                obstacle[i] = false;                
            }
        }
        // Si la lane précédente était une prairie, il y a un passage pour le poulet
        else{
            bool pass = false;
            for(int i = 0; i<VIEWLENGTH;i++){
                obstacle[i] = (rand()%(VIEWLENGTH - (score/300))) == 1;
                coin[i] = ((rand()%(FreqSpawnCoin) == 1) && !obstacle[i] && IndiceInLane(i));
                pass = pass || (!obstacle[i] && !((Prev->obstacle)[i] && IndiceInLane(i)));
            }
            while(!pass){
                int way = (rand()%LANELENGTH) + 3;
                coin[way] = ((rand()%(FreqSpawnCoin) == 1) && IndiceInLane(way));
                obstacle[way] = false;
                pass = pass || (!obstacle[way] && !((Prev->obstacle)[way]));
            }
        }
    }
    // Si la lane précédente était un lilypad, il y a un passage pour le poulet, pas d'arbres devant un lilypad
    else if((Prev->type) == 'l'){
        bool pass = false;
        for(int i = 0; i<VIEWLENGTH;i++){
            if(Prev -> obstacle[i]){
                obstacle[i] = false;
            }
            else{
                obstacle[i] = (rand()%(VIEWLENGTH - (score/300))) == 1;
            }
            coin[i] = ((rand()%(FreqSpawnCoin) == 1) && !obstacle[i] && IndiceInLane(i));
            pass = pass || (!obstacle[i] && !((Prev->obstacle)[i] && IndiceInLane(i)));
        }
        while(!pass){
            int way = (rand()%LANELENGTH) + 3;
            coin[way] = ((rand()%(FreqSpawnCoin) == 1) && IndiceInLane(way));
            obstacle[way] = false;
            pass = pass || (!obstacle[way] && !((Prev->obstacle)[way]));
        }
    }
    // Si il n'y a aucune contrainte
    else{
        bool pass = false;
        for(int i = 0; i<VIEWLENGTH;i++){
            obstacle[i] = (rand()%(VIEWLENGTH - (score/300)) == 1); //!Il y a un monde ou cela génére une lane pleine d'arbre, edge case a fix.
            coin[i] = ((rand()%(FreqSpawnCoin) == 1) && !obstacle[i] && IndiceInLane(i));
            pass = pass || ((!obstacle[i]) && IndiceInLane(i));
        }        
    }

    Lane* gen = createLane('p', true, 0, 0, 0,coin,obstacle);
    return gen;       
}

// Génère une lane train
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
        coin[i] = ((rand()%(FreqSpawnCoin) == 1) && IndiceInLane(i));
        obstacle[i] = false; //Pas d'obstacle si passe pas
    }
    Lane* gen = createLane('t',direction,10,10,0,coin,obstacle);
    return gen;
}

// Génère une lane lilypad en fonction de la map
Lane* genereRivièreLylipad(Map* map,int score){
    Lane* Prev = map->lane;
    bool* coin = calloc(VIEWLENGTH,sizeof(bool));
    bool* obstacle = malloc(sizeof(bool)*VIEWLENGTH);
    bool pass = false;
    bool pass2 = false;
    if(map -> next -> lane -> type == 'l'){
        pass2 = true;
    }
    // S'il n'y a qu'une lane lilypad avant celle-là
    if((Prev->type) == 'l' && !pass2){
        for(int i = 0; i<VIEWLENGTH;i++){
            // Vérifie qu'il y a un passage avec la lane précédente 
            if((Prev->obstacle)[i] && !pass && IndiceInLane(i)){
                obstacle[i] = true;
                coin[i] = ((rand()%6) == 1);
                pass =true;
            }
            else{
                bool lily = ((rand()%5 ==4)) && IndiceInLane(i);
                obstacle[i] = lily;
                
            }
        }
    }
    // S'il y a deux lanes lilypad avant celle-là
    else if((Prev->type) == 'l' && pass2){
        for(int i = 0; i<VIEWLENGTH;i++){
            // Vérifie qu'il y a un passage avec les deux dernières lanes
            if((Prev->obstacle)[i] && map -> next -> lane -> obstacle[i] && !pass && IndiceInLane(i)){
                obstacle[i] = true;
                coin[i] = ((rand()%6) == 1);
                pass =true;
            }
            else{
                bool lily = ((rand()%5 ==4)) && IndiceInLane(i);
                obstacle[i] = lily;
                
            }
        }
    }
    // Pas de lilypad derrière un arbre
    else if((Prev->type) == 'p'){
        for(int i = 0; i<VIEWLENGTH;i++){
            if((Prev->obstacle)[i] && !pass && IndiceInLane(i)){
                obstacle[i] = false;
                coin[i] = ((rand()%6) == 1);
                
            }
            else{
                bool lily = ((rand()%5 ==4)) && IndiceInLane(i);
                obstacle[i] = lily;
                pass = pass || lily;
                
            }
        }
        while(!pass){
            int a = rand()%(LANELENGTH -1) +4;
            if(!(Prev->obstacle)[a]){
                obstacle[a] = true; // * S'assure que les lilypad soit plus probablement centré.
                pass =true;
            }
        }
    }
    else{
        for(int i = 0; i<VIEWLENGTH;i++){
                bool lily = ((rand()%5 ==4) && IndiceInLane(i));
                obstacle[i] = lily;
                pass = pass || lily;              
            }
        if(!pass){
            // S'assure que les lilypad soit plus probablement centré
            obstacle[rand()%(LANELENGTH -1) +4] = true; 
        }
    }
    Lane* gen = createLane('l', true, 0, 0, 0,coin,obstacle);
    return gen;
}

// Donne une vitesse aléatoire en fonction du type de la lane
int speedProba(char laneType, int score){
    int random;
    switch(laneType){
        case 'r': //route
            random = rand()%100+1;
            // Entre 1 et 20 -> VitesseA = 20%
            // Entre 21 et 70 -> VitesseB = 50%
            // Entre 71 et 100 -> VitesseC = 30%
            if(BETWEEN(random,1,20)){return VitesseA;} 
            if(BETWEEN(random,21,70)){return VitesseB;}
            else{return VitesseC;}
        case 'b': //rondins
            random = rand()%100+1;
            // Entre 1 et 20 -> VitesseA = 20%
            // Entre 21 et 70 -> VitesseB = 50%
            // Entre 71 et 100 -> VitesseC = 30%
            if(BETWEEN(random,1,20)){return VitesseA;} 
            if(BETWEEN(random,21,70)){return VitesseB;}
            else{return VitesseC;}
        // Si ce n'est aucun des types précédents, il n'y a pas de vitesse à attribuer
        default: 
            return 0;
    }
}

// Donne un espace aléatoire entre deux obstacles en fonction du type de la lane
int spacingProba(char laneType, int score){
    int random;
    switch(laneType){
        case 'r': //route
            random = rand()%100+1;
            // Entre 1 et 20 -> VitesseA = 20%
            // Entre 21 et 70 -> VitesseB = 50%
            // Entre 71 et 100 -> VitesseC = 30%
            if(BETWEEN(random,1,60)){return SpacingB;}
            else{return SpacingC;}
        case 'b': //rondins
            random = rand()%100+1;
            // Entre 1 et 20 -> VitesseA = 20%
            // Entre 21 et 70 -> VitesseB = 50%
            // Entre 71 et 100 -> VitesseC = 30%
            if(BETWEEN(random,1,40)){return SpacingA;} 
            else{return SpacingB;}
        default: //aucun des types precedents -> pas de vitesse a attribuer
            return 0;
    }
}

// Donne une longueur d'obstacle aléatoire
int lenObstacleProba(int score){
    int random = rand()%100+1;
    // Entre 1 et 25 -> Taille 1 = 25%
    // Entre 26 et 75 -> Taille 2 = 50%
    // Entre 76 et 100 -> Taille 3 = 25%
    if(BETWEEN(random,1,25)){return 1;} 
    if(BETWEEN(random,26,75)){return 2;}
    else{return 3;}
}

// Génère le type de la prochaine lane de façon aléatoire
char laneProba(Map* map, int score){
    int random = rand()%100+1;
    if((map->next->lane->type == 'l' && map->lane->type=='l' && map->next->next->lane->type == 'l') || (map->next->lane->type == 'l' && map->lane->type=='p' )){
        while(random > 60 && random < 81){
            random = rand()%100+1;
        }
    }
    // Entre 1 et 35 -> Prairie 'p' 35%
    // Entre 36 et 60 -> Route 'r' 25%
    // Entre 61 et 80 -> Riviere Lylipad 'l' 20%
    // Entre 81 et 95 -> Riviere rondins 'b' 15%  
    // Entre 96 et 100 -> Train 't' 5%
    if(BETWEEN(random,1,35)){return 'p';}
    if(BETWEEN(random,36,60)){return 'r';}
    if(BETWEEN(random,61,80)){return 'l';}
    if(BETWEEN(random,81,95)){return 'b';}
    else{return 't';}
}


// Génère une lane route en fonction de la map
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
    int lenObstacle = lenObstacleProba(score);
    int speed = speedProba('r',score);
    int spacing = spacingProba('r',score);
    // On ne veut pas 3 lanes de mêmes paramètres d'affilée -> changement de la vitesse
    if((previous->type == 'r')&&(bprevious->type == 'r')){
        if(previous->direction == bprevious->direction && bprevious->direction == direction){
            if(previous->speed == bprevious->speed && bprevious->speed == speed){
                while(previous->speed == speed){
                    speed = speedProba('r',score);
                }
            }
        }
    }
    // De même pour les rondins
    if(previous->type == 'b'){
        if(previous->direction == direction){
            while(previous->speed == speed){
                speed = speedProba('r',score);
            }
        }
    }
    bool* coin = malloc((sizeof(bool))*VIEWLENGTH);
    bool* obstacle = malloc(sizeof(bool)*VIEWLENGTH);
    for(int i = 0; i < VIEWLENGTH; i++){
        coin[i] = ((rand()%(FreqSpawnCoin) == 1) && IndiceInLane(i));
        obstacle[i] = false;
    }

    return createLane('r',direction,speed,spacing,lenObstacle,coin,obstacle);
}


// Génère une lane route en fonction de la map
Lane* genereRondins(Map* map, int score){
    Lane* previous = map->lane;
    Lane* bprevious = (map->next)->lane;
    Lane* bbprevious = ((map->next)->next)->lane;
    bool direction = rand()%2;
    int lenObstacle = rand()%3+1;
    int speed = speedProba('b',score);
    int spacing = spacingProba('b',score);
    // Paramètres différents si la lane précédente est une lane de rondins ou de voitures
    if((previous->type)=='b' || (previous->type)=='r'){
        while(((previous->direction)==direction)&&((previous->speed)==speed)){
            if(rand()%2 == 0){
                speed = speedProba('b',score);
            }
            else{
                direction = rand()%2;
            }
        }
        if(((bprevious->type == 'b') && (bbprevious->type == 'b'))&& (previous->direction==direction)&&
        (bprevious->direction == direction)&&(bbprevious->direction == direction)){
            direction = !direction;    
        }
    }
    bool* coin = malloc(sizeof(bool)*VIEWLENGTH);
    bool* obstacle = malloc(sizeof(bool)*VIEWLENGTH);
    for(int i = 0; i < VIEWLENGTH; i++){
        coin[i] = false;
        obstacle[i] = false;
    }
    
    return createLane('b', direction, speed, spacing, lenObstacle, coin, obstacle);
}

// Renvoit la première case du tableau égale à -1
int getFirstVide(float* tab){
    for(int i=0;i<VIEWLENGTH;i++){
        if(tab[i] < 0.){
            return i;
        }
    }
    return 0;
}

// Renvoit la plus petite coordonnée positive
int getPlusPetit(float* tab){
    int min = 0;
    for(int i=1;i<VIEWLENGTH;i++){
        if(tab[i] >= 0. && tab[i] < tab[min]){
            min = i;
        }
    }
    return min;
}

// Renvoit la plus grande coordonnée positive
int getPlusGrand(float* tab){
    int min = 0;
    for(int i=1;i<VIEWLENGTH;i++){
        if(tab[i] > tab[min]){
            min = i;
        }
    }
    return min;
}

// Met à jour les rondins, les voitures et le train
void updateLane(Lane* l ,int time){
    // EN fonction du temps passé, le train passe ou non
    if(l->type == 't'){
        if(l->timer - time <= 0){
            if((l->coords)[0] == 0.){
                l->timer = 7500;
                (l->coords)[0] = -1.;
            }
            else{
                l->timer = 3000;
                (l->coords)[0] = 0.;
            }
        }
        else{
            l->timer = l->timer - time;
        }
    }
    else{
        // Fait avancer les voitures déjà sur la lane
        for(int i = 0;i<VIEWLENGTH;i++){
            if((l->coords)[i] != -1.){
                if(l->direction){
                    (l->coords)[i] = ((l->coords)[i] + (l->speed) * 0.001 * time);
                }
                else{
                    (l->coords)[i] = ((l->coords)[i] - (l->speed) * 0.001 * time);
                }
                // Efface les voitures si elles sortent de la lane
                if ((l->coords)[i] < 0 || (l->coords)[i] >= 150.){
                    (l->coords)[i] = -1.;
                }
            }
        }
        // Génère les nouvelles voitures qui arrivent sur la lane
        if(l->direction){
            if(l->coords[getPlusPetit(l->coords)] - (10 * (l-> spacing + l->lenObstacle)) >= 0.){
                l->coords[getFirstVide(l->coords)] = l->coords[getPlusPetit(l->coords)] - (10 * (l-> spacing + l->lenObstacle));
            }
        }
        else{
            if(l->coords[getPlusGrand(l->coords)] + (10 * (l-> spacing + l->lenObstacle)) < 150.){
                l->coords[getFirstVide(l->coords)] = l->coords[getPlusGrand(l->coords)] + (10 * (l-> spacing + l->lenObstacle));
            }
        }
    }
}

// Met à jour la map
void updateMap(Map* map,int time){
    while(map->next != NULL){
        if((map->lane)->type== 'r' || ((map->lane)->type) == 'b' || ((map->lane)->type)== 't'){
            updateLane(map->lane,time);
        }
        map = map->next;
    }
}

bool* reverseObstacle(bool* tabBool){
    for(int i=0; i<VIEWLENGTH; i++){
        if(*(tabBool+i)){
            *(tabBool+i)=false;
        }
        else{
            *(tabBool+i)=true;
        }
    }
    return tabBool;
}

// Traduit les coordonnées des obstacles sur la lane à laquelle ils appartiennent
void coordsToObstacle(Lane* lane){
    int len = lane->lenObstacle;
    bool* obstacle = calloc(VIEWLENGTH,sizeof(bool));
    for(int i = 0; i<VIEWLENGTH;i++){
        // Si le train passe ou pas
        if(lane -> type == 't'){
            if(lane->coords[0] >= 0.){
                obstacle[i] = true;
            }
            else{
                obstacle[i] = false;
            }
        }
        // Trace les voitures et les rondins dans le tableau obstacle
        else if((lane->coords)[i] >= 0.){
            int pos = (lane->coords)[i]/10;
            if(pos >= VIEWLENGTH){
                pos = 14;
            }
            if (pos<0){
                pos = 0;
            }
            if(lane-> direction){
                for(int j=0; j<len;j++){
                    if((pos+j) >=0 && (pos+j) < VIEWLENGTH){
                        obstacle[pos+j] = true;
                    }
                }
            }
            else{
                for(int j=0; j<len;j++){
                    if((pos-j) >=0 && (pos-j) < VIEWLENGTH){
                        obstacle[pos-j] = true;
                    }
                }
            }
        }
    }
    bool* old_obstacle = lane->obstacle;
    lane -> obstacle = obstacle;
    free(old_obstacle);
}

// Donne la lane y
Lane* laneY(Map* map,int y){
    while(y>0){
        map = map -> next;
        y--;
    }
    return map -> lane;
}

// Donne la map de la lane y
Map* mapY(Map* map,int y){
    while(y>0){
        map = map -> next;
        y--;
    }
    return map;
}

// Copie un tableau de bool
bool* tabBoolCopy(bool* tab){
    if (tab==NULL){
        return NULL;
    }
    bool* copiedTab = malloc(sizeof(bool) * VIEWLENGTH);
    for(int i = 0; i < VIEWLENGTH; i++){
        copiedTab[i] = tab[i];
    }
    return copiedTab;
}

// Copie un tableau de int
int* tabIntCopy(int* tab){
    if (tab==NULL){
        return NULL;
    }
    else{
        int* copiedTab = malloc(sizeof(int) * VIEWLENGTH);
        for(int i = 0; i < VIEWLENGTH; i++){
            copiedTab[i] = tab[i];
        }
        return copiedTab;
    }
}

// Copie un tableau de float
float* tabFloatCopy(float* tab){
    float* copiedTab = malloc(sizeof(float)* VIEWLENGTH);
    for(int i = 0; i < VIEWLENGTH; i++){
        copiedTab[i] = tab[i];
    }
    return copiedTab;
}

// Duplique la map sans que les modifications de la 2e map impacte la map passée en argument
Map* mapCopy(Map* map){
    Map* copiedMap = NULL;
    Map* current = map;

    while(!emptyMap(current)){
        Lane* lane = current->lane;

        Lane* copiedLane = createLane(lane->type,lane->direction,lane->speed,
        lane->spacing,lane->lenObstacle,tabBoolCopy(lane->coin),tabBoolCopy(lane->obstacle));

        // Copie les coordonnées
        float* toDel = copiedLane->coords;
        copiedLane->coords = tabFloatCopy(lane->coords);
        free(toDel);

        copiedMap = addLaneToMap(copiedMap,copiedLane);
        current = current->next;
    }
    // On remet tout dans le bon ordre
    Map* returnedMap = NULL;
    current = copiedMap;

    while(!emptyMap(current)){
        returnedMap = addLaneToMap(returnedMap,current->lane);
        current = current->next;
    }

    while(!emptyMap(copiedMap)){
        Map* tmp = copiedMap;
        copiedMap = copiedMap->next;
        free(tmp);
    }

    return returnedMap;
}

// Met à jour les routes et les rondins
void avancement(Map* map){
    // Met à jour les coordonnées des rondins et des voitures
    updateMap(map,1500);
    while(map != NULL){
        if(map -> lane -> type == 'r' || map -> lane -> type == 'b' || map -> lane -> type == 't'){
            // Met à jour le tableau obstacle
            coordsToObstacle(map->lane);
        }
        map = map -> next;
    }
}

// Définit les lanes de départ qui sont des prairies bien spécifiques
Lane* starterLane(void){
    bool* coin = malloc((sizeof(bool))*VIEWLENGTH);
    bool* obstacle = malloc(sizeof(bool)*VIEWLENGTH);
    for(int i = 0; i < VIEWLENGTH; i++){
        coin[i] = false;
        if(i > 10 || i<5){obstacle[i] = true;}
        else{obstacle[i] = false;}
    }
    Lane* lane = createLane('p', true, 0, 0, 0,coin,obstacle);
    return lane;
}

// Définit la map de départ avec nb lanes
Map* startMap(int nbLanesPerMap){
    Map* map = createMap();
    map = addLaneToMap(map,starterLane());
    map = addLaneToMap(map,starterLane());
    map = addLaneToMap(map,starterLane());
    map = addLaneToMap(map,starterLane());
    map = addLaneToMap(map,starterLane());
    map = addLaneToMap(map,starterLane());
    map = addLaneToMap(map,starterLane());
    int tempNbLanes = 7;
    while (tempNbLanes < nbLanesPerMap){
        char nextLaneType = laneProba(map,0);
        switch (nextLaneType)
        {
        case 'p':
            map = addLaneToMap(map,generePrairie(map,0));
            break;
        case 'r':
            map = addLaneToMap(map,genereRoute(map,0));
            break;
        case 'l':
            map = addLaneToMap(map,genereRivièreLylipad(map,0));
            break;
        case 'b':
            map = addLaneToMap(map,genereRondins(map,0));
            break;
        case 't':
            map = addLaneToMap(map,genereTrain());
            map -> lane -> timer = 15000;
            break;    
        default:
            break;
        }
        tempNbLanes += 1;
    }
    return map;
}

// Fait défiler le fond de couleur toutes les 2 commandes tapées
Map* fond_defil(Map *map,int score) {/*Retire lane du bas et ajoute lane du haut*/
    // Choix du type de la nouvelle lane
    char nextLaneType = laneProba(map,0);
    // Ajoute une nouvelle lane
    switch (nextLaneType){
        case 'p':
            map = addLaneToMap(map,generePrairie(map,score));
            break;
        case 'r':
            map = addLaneToMap(map,genereRoute(map,score));
            // Traduit les coordonnées dans le tableau obstacle
            coordsToObstacle(map -> lane);
            break;
        case 'l':
            map = addLaneToMap(map,genereRivièreLylipad(map,score));
            break;
        case 'b':
            map = addLaneToMap(map,genereRondins(map,score));
            // Traduit les coordonnées dans le tableau obstacle
            coordsToObstacle(map -> lane);
            break;
        case 't':
            map = addLaneToMap(map,genereTrain());
            map -> lane -> timer = 15000;
            coordsToObstacle(map -> lane);
            break;    
        default:
            fprintf(stderr,"fond_defil(): switch case: Type non connu\n");
            break;
    }
    // Supprime la dernière lane
    removeLaneFromMap(map);
    return map;
}
