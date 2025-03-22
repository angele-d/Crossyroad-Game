#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "structures.h"


int main(void){
    Coords* c = createCoords();
    removeCoords(c);

    bool* tab1 = malloc(sizeof(bool)*2); tab1[0]=false; tab1[1]=false;
    bool* tab2 = malloc(sizeof(bool)*2); tab2[0]=false; tab2[1]=false;
    Lane* lane = createLane('p',false,0,0,0,tab1,tab2);
    
    Map* map = createMap();
    printf("%d \n",emptyMap(map));
    printf("%d \n",emptyLane(map->lane));
    
    map = addLaneToMap(map,lane);
    printf("%p\n",map->next);
    map = addLaneToMap(map,lane);
    printf("%p\n",map->next);
    map = addLaneToMap(map, lane);
    printf("%p\n",map->next);
    removeLaneFromMap(map);
    printf("%d \n",emptyMap(map));
    printf("%d \n",emptyLane(map->lane));
    removeLaneFromMap(map);
    printf("%p\n",map);
    removeMap(map);
    return 0;
}
