#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct coords{
float* tab; //Coord de l'avant de chaque vehicule 
} Coords;

typedef struct lane{
char type;
bool direction;
float speed;
float spacing;
Coords* c;
bool* coin;
bool* obstacle;
} Lane;

typedef struct map{
Lane* lane;
struct map* next;
} Map;

bool emptyMap(Map* map){
    return (map->lane == NULL && map->next == NULL);
}

bool emptyLane(Lane* lane){
    return (lane == NULL);
}

Coords* createCoords(){
    Coords* c = malloc(sizeof(Coords));
    c->tab = malloc(sizeof(float)*10);
    for(int i = 0; i < 10; i++){
        c->tab[i] = -1.;
    }
    return c;
}

void removeCoords(Coords* c){
    free(c->tab);
}

Lane* createLane(char type, bool direction, float speed, float spacing, bool* coin, bool* obstacle){
    Lane* newlane = malloc(sizeof(Lane));
    newlane->type = type;
    newlane->direction = direction;
    newlane->speed = speed;
    newlane->spacing = spacing;
    newlane->c = createCoords();
    newlane->coin = coin;
    newlane->obstacle = obstacle;
    return newlane;
}

void removeLane(Lane* lane){
    free(lane->coin);
    free(lane->obstacle);
    removeCoords(lane->c);
    free(lane);
}

Map* createMap(){
    Map* map = malloc(sizeof(Map));
    map->lane = NULL;
    map->next = NULL;
    return map;
}

void removeMap(Map* map){
    while(!emptyMap(map))
    {
        Map* temp = NULL;
        temp = map;
        map = map->next;
        removeLane(temp->lane);
        free(temp);
    }
    free(map);
}

/*
Derniere lane ajoutee = celle tout en haut
Donc Ajouter lane = mettre en tete
Retirer lane = parcours jusqu'au bout et supprimer derniere lane
*/
Map* addLaneToMap(Map* map, Lane* lane){
    Map* newMap = createMap();
    newMap->lane = lane;
    newMap->next = map;
    return newMap;
}

void removeLaneFromMap(Map* map){
    if(!emptyMap(map)){
        while((map->next)->next != NULL){
            map = map->next;
        }
        Map* lastMap = (map->next);
        map->next = NULL;
        removeMap(lastMap);
    }
    else {fprintf(stderr,"removeLaneFromMap: la map est vide\n");}
}

int main(){
    Coords* c = createCoords();
    removeCoords(c);
    bool* tab1 = malloc(sizeof(bool)*2); tab1[0]=false; tab1[1]=false;
    bool* tab2 = malloc(sizeof(bool)*2); tab2[0]=false; tab2[1]=false;
    Lane* lane = createLane('V',false,0.5,0.5,tab1,tab2);
    removeLane(lane);
    Map* map = createMap();
    printf("%d \n",emptyMap(map));
    printf("%d \n",emptyLane(map->lane));
    removeMap(map);
    return 0;
}