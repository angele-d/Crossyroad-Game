#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"

// IA qui va tout droit
int* IA_1(Map* map,int xPoulet, int yPoulet){
    /*Va toujours tout droit peu importe s'il y a un obstacle (arbre etc..) devant*/
    int* coordsReturn = malloc(sizeof(int)*2);
    coordsReturn[0] = xPoulet;
    Lane* laneSuiv = laneY(map,yPoulet+1);
    if((laneSuiv->type == 'p') && (laneSuiv->obstacle[xPoulet])){ //Si arbre devant
        coordsReturn[1] = yPoulet;
    }
    else{coordsReturn[1] = yPoulet+1;}
    return coordsReturn;
}

// IA qui va tout droit et va vers le centre si il y a un obstacle devant
int* IA_2(Map* map,int xPoulet, int yPoulet){
    /*NB:
    - Si 3 arbres alignés en 6,7,8 --> le poulet se bloque (on garde ou pas ????)
    */
    int* coordsReturn = malloc(sizeof(int)*2);
    Lane* laneSuiv = laneY(map,yPoulet+1);
    if((laneSuiv->type == 'p') && (laneSuiv->obstacle[xPoulet])){ //Arbre devant
        if(xPoulet == 7){ //On est au milieu
            if(rand()%2 == 0){coordsReturn[0] = xPoulet-1;} //va à gauche
            else{coordsReturn[0] = xPoulet+1;} //va à droite 
        }
        else if(BETWEEN(xPoulet,0,6)){ //On est + à gauche
            coordsReturn[0] = xPoulet+1;
        }
        else{ //On est + à droite
            coordsReturn[0] = xPoulet-1;
        }
        coordsReturn[1] = yPoulet;
        return coordsReturn;
    }
    else{
        coordsReturn[0] = xPoulet; coordsReturn[1] = yPoulet+1;
        return coordsReturn;
    }
}

/*
// IA 
int* IA_3(Map* map,int xPoulet, int yPoulet){}

int* IA_4(Map* map,int xPoulet, int yPoulet){}

int* IA_5(Map* map,int xPoulet, int yPoulet){}

int* IA_6(Map* map,int xPoulet, int yPoulet){}

int* IA_7(Map* map,int xPoulet, int yPoulet){}

int* IA_8(Map* map,int xPoulet, int yPoulet){}

int* IA_9(Map* map,int xPoulet, int yPoulet){}

int* IA_10(Map* map,int xPoulet, int yPoulet){}

*/


int main(void){
    return 0;
}
