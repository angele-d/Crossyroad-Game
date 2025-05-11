#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"

Map* init3LanesToMap(void){
    Map* map = createMap();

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
    Lane* laneb = createLane('r',false,1,1,1,tab1b,tab2b);

    map = addLaneToMap(map,lane);
    map = addLaneToMap(map,lanea);
    map = addLaneToMap(map,laneb);
    return map;
}

int classicTest(void){
    Map* map = init3LanesToMap();

    /*Fonctions testees:
    generePrairie
    genereTrain
    passageTrain
    genereRiviereLylipad (1 & 2 lanes à la suite)
    genereRoute (normalement plusieurs a la suite fait au moins 1 param different)
    genereRondins
    updateLane

    */
    Lane* lane = genereRondins(map,0);
    map = addLaneToMap(map,lane);
    Lane* lane2 = genereRondins(map,0);
    map = addLaneToMap(map,lane2);
    printMap(map);

    updateMap(map,5);
    printMap(map);

    bool* tab1c = malloc(sizeof(bool)*15); 
    for(int i=0;i<15;i++){tab1c[i] = false;}
    bool* tab2c = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab2c[i] = false;}
    Lane* lanec = createLane('b',false,1,2,2,tab1c,tab2c);
    printLane(lanec);

    Lane* laneStart = starterLane();
    printLane(laneStart);
    /*
    Map* mapStart = startMap();
    printMap(mapStart);
    
    removeMap(mapStart);*/
    removeMap(map);
    removeLane(lanec);
    removeLane(laneStart);
    return 0;
}

int testRondins(void){
    Map* map = createMap();
    bool* tab1 = malloc(sizeof(bool)*15); 
    for(int i=0;i<15;i++){tab1[i] = false;}
    bool* tab2 = malloc(sizeof(bool)*15); 
    for(int i=0;i<15;i++){tab2[i] = false;}
    Lane* lane1 = createLane('b',1,VitesseB,SpacingA,2,tab1,tab2);
    map = addLaneToMap(map,lane1);

    bool* tab1a = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab1a[i] = false;}
    bool* tab2a = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab2a[i] = false;}
    Lane* lane2 = createLane('p',false,1,1,1,tab1a,tab2a);
    map = addLaneToMap(map,lane2);

    int count = 0;
    while(count <= 10){
        printf("Count: %d\n",count);
        avancement(map);
        printLane(map->next->lane);
        sleep(5);
        count+=1;
    }
    removeMap(map);
    return 0;
}

int main(void){
    //classicTest();
    testRondins();
    return 0;
}

