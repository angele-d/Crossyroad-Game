#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"

int droit(Map* map, int x, int y){
    Lane* lane = laneY(map,y);
    if(lane->type != 'b' && lane->type != 'l' && lane->obstacle[x]){
        return -2;
    }
    else{
        return 2;
    }
}

int max(int a, int b){
    if(a<=b){
        return b;
    }
    else{
        return a;
    }
}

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

// IA avance si pas de voitures ou rondins ou pas train
int* IA_3(Map* map,int xPoulet, int yPoulet){
    int* coordsReturn = malloc(sizeof(int)*2);
    coordsReturn[0] = xPoulet;
    Lane* laneSuiv = laneY(map,yPoulet+1);
    if((laneSuiv->type == 'p') && (laneSuiv->obstacle[xPoulet])){ //Si arbre devant
        coordsReturn[1] = yPoulet;
    }
    else if((laneSuiv->type == 'b') && (!laneSuiv->obstacle[xPoulet])){ //Si aucun rondins devant
        coordsReturn[1] = yPoulet;
    }
    else if((laneSuiv->type == 'r') && (laneSuiv->obstacle[xPoulet])){ //Si voiture devant
        coordsReturn[1] = yPoulet;
    }
    else if((laneSuiv->type == 't') && (laneSuiv->coords[0]) >= 0.){ //Si train en marche
        coordsReturn[1] = yPoulet;
    }
    else{
        coordsReturn[1] = yPoulet+1;
    }
    return coordsReturn;
}

// IA avance si pas de voitures ou rondins ou pas train et se dirige vers nénuphar et contourne arbre
int* IA_4(Map* map,int xPoulet, int yPoulet){
    int* coordsReturn = malloc(sizeof(int)*2);
    coordsReturn[0] = xPoulet;
    Lane* lane = laneY(map,yPoulet);
    Lane* laneSuiv = laneY(map,yPoulet+1);
    if((laneSuiv->type == 'p') && (laneSuiv->obstacle[xPoulet])){ //Si arbre devant
        if((lane->obstacle[xPoulet-1] && !(lane->type == 'b')) || yPoulet<5){
            coordsReturn[0] = xPoulet+1;
        }
        else if((lane->obstacle[xPoulet+1] && !(lane->type == 'b')) || yPoulet>7){
            coordsReturn[0] = xPoulet-1;
        }
        coordsReturn[1] = yPoulet;
    }
    else if(((laneSuiv->type == 'b') && (!laneSuiv->obstacle[xPoulet])) || ((laneSuiv->type == 'r') && (laneSuiv->obstacle[xPoulet])) || ((laneSuiv->type == 't') && (laneSuiv->coords[0]) >= 0.)){
        coordsReturn[1] = yPoulet;
    }
    else if(laneSuiv->type == 'l' && (!laneSuiv->obstacle[xPoulet])){ //Cherche lilypad
        int i = 3;
        while((!laneSuiv->obstacle[i]) && !(lane->type == 'b')){
            i++;
        }
        if((lane->obstacle[xPoulet-1] && !(lane->type == 'b')) || (i>xPoulet && !(lane->type == 'b'))){
            coordsReturn[0] = xPoulet+1;
        }
        else if(((lane->obstacle[xPoulet+1] && !(lane->type == 'b'))) || (i<xPoulet && !(lane->type == 'b'))){
            coordsReturn[0] = xPoulet-1;
        }
        coordsReturn[1] = yPoulet;
    }
    else{
        coordsReturn[1] = yPoulet+1;
    }
    return coordsReturn;}

// IA avance si pas de voitures ou rondins ou pas train et se dirige vers chemin nénuphar et contourne arbre
int* IA_5(Map* map,int xPoulet, int yPoulet){int* coordsReturn = malloc(sizeof(int)*2);
    coordsReturn[0] = xPoulet;
    Lane* lane = laneY(map,yPoulet);
    Lane* laneSuiv = laneY(map,yPoulet+1);
    Lane* laneSuivSu = laneY(map,yPoulet+2);
    Lane* laneSuivSuSu = laneY(map,yPoulet+3);
    if((laneSuiv->type == 'p') && (laneSuiv->obstacle[xPoulet])){ //Si arbre devant
        if((lane->obstacle[xPoulet-1] && !(lane->type == 'b')) || yPoulet<5){
            coordsReturn[0] = xPoulet+1;
        }
        else if((lane->obstacle[xPoulet+1] && !(lane->type == 'b')) || yPoulet>7){
            coordsReturn[0] = xPoulet-1;
        }
        coordsReturn[1] = yPoulet;
    }
    else if(((laneSuiv->type == 'b') && (!laneSuiv->obstacle[xPoulet])) || ((laneSuiv->type == 'r') && (laneSuiv->obstacle[xPoulet])) || ((laneSuiv->type == 't') && (laneSuiv->coords[0]) >= 0.)){
        coordsReturn[1] = yPoulet;
    }
    else if(laneSuiv->type == 'l'){ //Cherche chemin lilypad
        int i = 3;
        if(laneSuivSu -> type == 'l' && laneSuivSuSu -> type == 'l'){
            while(((!laneSuiv->obstacle[i]) || (!laneSuivSu->obstacle[i]) || (!laneSuivSuSu->obstacle[i])) && !(lane->type == 'b')){
                i++;
            }
        }
        else if(laneSuivSu -> type == 'l'){
            while(((!laneSuiv->obstacle[i]) || (!laneSuivSu->obstacle[i])) && !(lane->type == 'b')){
                i++;
            }
        }
        else{
            while((!laneSuiv->obstacle[i]) && !(lane->type == 'b')){
                i++;
            }
        }
        if(i == xPoulet){
            coordsReturn[1] += 1;
        }
        else if((lane->obstacle[xPoulet-1] && !(lane->type == 'b')) || (i>xPoulet && !(lane->type == 'b'))){
            coordsReturn[0] = xPoulet+1;
            coordsReturn[1] = yPoulet;
        }
        else if(((lane->obstacle[xPoulet+1] && !(lane->type == 'b'))) || (i<xPoulet && !(lane->type == 'b'))){
            coordsReturn[0] = xPoulet-1;
            coordsReturn[1] = yPoulet;
        }
    }
    else{
        coordsReturn[1] = yPoulet+1;
    }
    return coordsReturn;
    }

// IA Min/Max
int* IA_6(Map* map,int xPoulet, int yPoulet){
    int a1;
    int b1;
    int c1;
    int d1;
    int a2;
    int b2;
    int c2;
    int d2;
    int* coordsReturn = malloc(sizeof(int)*2);
    // Poulet peut aller à droite ?
    int a = droit(map,xPoulet+1, yPoulet);
    // Poulet peut aller à gauche ?
    int b = droit(map,xPoulet-1, yPoulet);
    // Poulet peut aller en haut ?
    int c = droit(map,xPoulet, yPoulet+1);
    // Poulet peut aller en bas ?
    int d = droit(map,xPoulet, yPoulet-1);
    avancement(map);
    if(a > 0){
        // Poulet peut aller à droite ?
        a1 = droit(map,xPoulet+2, yPoulet);
        // Poulet peut aller à gauche ?
        b1 = droit(map,xPoulet, yPoulet);
        // Poulet peut aller en haut ?
        c1 = droit(map,xPoulet+1, yPoulet+1);
        // Poulet peut aller en bas ?
        d1 = droit(map,xPoulet+1, yPoulet-1);
        int x = max(a1,b1);
        int y = max(x,c1);
        int z = max(d1,y);
        if(a1 == z){
            a += a1;
        }
        else if(b1 == z){
            a += b1;
        }
        else if(c1 == z){
            a += c1+1;
        }
        else{
            a += d1-1;
        }
    }
    if(b > 0){
        // Poulet peut aller à droite ?
        a1 = droit(map,xPoulet, yPoulet);
        // Poulet peut aller à gauche ?
        b1 = droit(map,xPoulet-2, yPoulet);
        // Poulet peut aller en haut ?
        c1 = droit(map,xPoulet-1, yPoulet+1);
        // Poulet peut aller en bas ?
        d1 = droit(map,xPoulet-1, yPoulet-1);
        int x = max(a1,b1);
        int y = max(x,c1);
        int z = max(d1,y);
        if(a1 == z){
            b += a1;
        }
        else if(b1 == z){
            b += b1;
        }
        else if(c1 == z){
            b += c1+1;
        }
        else{
            b += d1-1;
        }
    }
    if(c > 0){
        c += 1;
        // Poulet peut aller à droite ?
        a1 = droit(map,xPoulet+1, yPoulet+1);
        // Poulet peut aller à gauche ?
        b1 = droit(map,xPoulet-1, yPoulet+1);
        // Poulet peut aller en haut ?
        c1 = droit(map,xPoulet, yPoulet+2);
        // Poulet peut aller en bas ?
        d1 = droit(map,xPoulet, yPoulet);
        int x = max(a1,b1);
        int y = max(x,c1);
        int z = max(d1,y);
        if(a1 == z){
            c += a1;
        }
        else if(b1 == z){
            c += b1;
        }
        else if(c1 == z){
            c += c1+1;
        }
        else{
            c += d1-1;
        }
    }
    if(d > 0){
        d -= 1;
        // Poulet peut aller à droite ?
        a1 = droit(map,xPoulet+1, yPoulet-1);
        // Poulet peut aller à gauche ?
        b1 = droit(map,xPoulet-1, yPoulet-1);
        // Poulet peut aller en haut ?
        c1 = droit(map,xPoulet, yPoulet);
        // Poulet peut aller en bas ?
        d1 = droit(map,xPoulet, yPoulet-2);
        int x = max(a1,b1);
        int y = max(x,c1);
        int z = max(d1,y);
        if(a1 == z){
            d += a1;
        }
        else if(b1 == z){
            d += b1;
        }
        else if(c1 == z){
            d += c1+1;
        }
        else{
            d += d1-1;
        }
    }
    int x = max(a,b);
    int y = max(x,c);
    int z = max(d,y);
    if(a == z){
        coordsReturn[0]= xPoulet+1;
        coordsReturn[1]= yPoulet;
    }
    else if(b == z){
        coordsReturn[0]= xPoulet-1;
        coordsReturn[1]= yPoulet;
    }
    else if(c == z){
        coordsReturn[0]= xPoulet;
        coordsReturn[1]= yPoulet+1;
    }
    else{
        coordsReturn[0]= xPoulet;
        coordsReturn[1]= yPoulet-1;
    }
    return coordsReturn;
}
/*
// IA Neat(algo dispo sur drive 1A)
int* IA_7(Map* map,int xPoulet, int yPoulet){}

// IA Dijkstra
int* IA_8(Map* map,int xPoulet, int yPoulet){}

*/
