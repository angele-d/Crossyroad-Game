#include <stdio.h>
#include <stdlib.h>
#include "../lanes.h"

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
    
    Map* mapStart = startMap(NbLanesPerMap);
    printMap(mapStart);
    
    removeMap(mapStart);
    removeMap(map);
    removeLane(lanec);
    removeLane(laneStart);
    return 0;
}

int testMapCopy(void){
    
    Map* map = startMap(NbLanesPerMap);
    //printMap(map);
    printf("Now les modifs sur map\n");
    Map* copiedMap = mapCopy(map);
    printf("Fonction en elle meme fonctionne\n");
    //printMap(copiedMap);
    
    removeLaneFromMap(copiedMap);
    printMap(map);
    printMap(copiedMap);

    removeMap(map);
    removeMap(copiedMap);
    return 0;
}

int testRondins(void){
    Map* map = createMap();
    
    bool* tab1a = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab1a[i] = false;}
    bool* tab2a = malloc(sizeof(bool)*15);
    for(int i=0;i<15;i++){tab2a[i] = false;}
    Lane* lane2 = createLane('p',false,1,1,1,tab1a,tab2a);
    map = addLaneToMap(map,lane2);
    
    bool* tab1 = malloc(sizeof(bool)*15); 
    for(int i=0;i<15;i++){tab1[i] = false;}
    bool* tab2 = malloc(sizeof(bool)*15); 
    for(int i=0;i<15;i++){tab2[i] = false;}
    /* Répertoire tests étudiés
    (pour tester, copiez collez la ligne à la place de la ligne en dessous du commentaire)

    Lane* laneRondin = createLane('b',1,VitesseB,SpacingA,2,tab1,tab2); 
    Lane* laneRondin = createLane('b',1,VitesseA,SpacingA,2,tab1,tab2); 
    ---> PB : SpacingA + length=2 --> init de createCoords fait espace 3 puis espace 2
    
    Lane* laneRondin = createLane('b',1,VitesseA,SpacingA,3,tab1,tab2);
    ---> PB : Count 3->9 : Tjrs meme obstacle au meme endroit
        Count 10: 6e case devient obstacle
                Sachant que à droite c'est 3 zéros à la suite (on a fini 1 rondin)
            du coup ensuite ça continue avec un rondin de taille 3 et un taille 6 
            et à mon avis ça refait pareil lorsque celui de taille 3 quitte 
            l'affichage
        ----> surement vous avez replacé direct le rondin au début 
    ---> C'est normal ou pas que durant 6 itérations obstacle ne change pas ???
 
    Lane* laneRondin = createLane('b',1,VitesseA,SpacingB,3,tab1,tab2);
    ---> PB : espace est à 5 puis passe à 4 (1e rondin bouge) puis à 5 (2e rondin bouge)
        etc...
        3 itérations entre mouvement d'1 rondin puis l'autre

    Lane* laneRondin = createLane('b',1,VitesseB,SpacingB,3,tab1,tab2);
    ---> OK : 1 itération entre mouvement d'1 rondin puis l'autre

    Lane* laneRondin = createLane('b',1,VitesseB,SpacingA,3,tab1,tab2);
    ---> PB: A partir de count 5: 6 rondins à côté

    Lane* laneRondin = createLane('b',1,VitesseA,SpacingA,1,tab1,tab2);
    ---> c'est normal que ça prenne 6 itérations pour bouger ?
    
    Lane* laneRondin = createLane('b',1,VitesseB,SpacingB,1,tab1,tab2);
    ---> PB : Espace commence avec espaces de 4 et 3
        Puis Espaces de 4 et 3 suivant avancement 1 par 1 des rondins
        Lorsque 1 rondin disparait -> apparait au debut avec espace de 5 ?????
    ---> OK : 1 itération entre mouvement d'1 rondin puis l'autre
    */
    Lane* laneRondin = createLane('b',1,VitesseB,SpacingA,3,tab1,tab2);
    map = addLaneToMap(map,laneRondin);

    int count = 1;
    while(count <= 30){
        printf("Count: %d\n",count);
        avancement(map);
        printLane(map->lane);
        //sleep(2);
        count+=1;
    }
    removeMap(map);
    return 0;
}

int main(void){
    //classicTest();
    //testRondins();
    testMapCopy();
    return 0;
}

