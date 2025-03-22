#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "structures.h"


int main(void){
    Coords* c = createCoords(20);
    removeCoords(c);

    bool* tab1 = malloc(sizeof(bool)*2); tab1[0]=false; tab1[1]=false;
    bool* tab2 = malloc(sizeof(bool)*2); tab2[0]=false; tab2[1]=false;
    bool* tab1a = malloc(sizeof(bool)*2); tab1a[0]=false; tab1a[1]=false;
    bool* tab2a = malloc(sizeof(bool)*2); tab2a[0]=false; tab2a[1]=false;
    bool* tab1b = malloc(sizeof(bool)*2); tab1b[0]=false; tab1b[1]=false;
    bool* tab2b = malloc(sizeof(bool)*2); tab2b[0]=false; tab2b[1]=false;
    Lane* lane = createLane('p',false,1,1,1,tab1,tab2);
    Lane* lanea = createLane('p',false,1,1,1,tab1a,tab2a);
    Lane* laneb = createLane('p',false,1,1,1,tab1b,tab2b);
    
    Map* map = createMap();
    printf("%d \n",emptyMap(map));
    printf("%d \n",emptyLane(map->lane));
    
    map = addLaneToMap(map,lanea);
    int n =nbrLane(map);
    printf("%d \n",n);
    removeLaneFromMap(map);
    map = addLaneToMap(map,lane);
    n =nbrLane(map);
    printf("%d \n",n);
    map = addLaneToMap(map,laneb);
    n =nbrLane(map);
    printf("%d \n",n);
    printf("%d \n",emptyMap(map));
    printf("%d \n",emptyLane(map->lane));
    removeMap(map);
    return 0;
}
