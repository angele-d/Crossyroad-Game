#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../structures.h"


int main(void){
    float* coords = createCoords(20);
    free(coords);

    bool* tab1 = malloc(sizeof(bool)*15); 
    for(int i=0;i<15;i++){tab1[i] = false;}
    bool* tab2 = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab2[i] = false;}
    bool* tab1a = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab1a[i] = false;}
    bool* tab2a = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab2a[i] = false;}
    bool* tab1b = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab1b[i] = false;}
    bool* tab2b = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab2b[i] = false;}
    Lane* lane = createLane('p',false,1,1,1,tab1,tab2);
    Lane* lanea = createLane('p',false,1,1,1,tab1a,tab2a);
    Lane* laneb = createLane('p',false,1,1,1,tab1b,tab2b);
    
    Map* map = createMap();
    printf("%d \n",emptyMap(map));
    printf("%d \n",emptyLane(map->lane));
    map = addLaneToMap(map,lanea);
    map = addLaneToMap(map,lane);
    removeLaneFromMap(map);
    removeLaneFromMap(map);
    map = addLaneToMap(map,laneb);
    
    printf("%d \n",emptyMap(map));
    printMap(map);
    removeMap(map);
    //removeLane(lane);
    //removeLane(lanea);
    //removeLane(laneb);
    return 0;
}
