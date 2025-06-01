#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"
#include "IA.h"
#include "dijkstra.h"
#include "poulet.h"

int droit(Map* map, int x, int y){
    Lane* lane = laneY(map,y);
    if(x<3 || x>9 || y<0 || y>14 || (lane->type != 'b' && lane->type != 'l' && lane->obstacle[x])){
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

int val(int a, int a2, int b2, int c2, int d2){
    int x = max(a2,b2);
    int y = max(x,c2);
    int z = max(d2,y);
    if(a2 == z){
        a += a2;
    }
    else if(b2 == z){
        a += b2;
    }
    else if(c2 == z){
        a += c2+1;
    }
    else{
        a += d2-1;
    }   
    return a;          
}

int phase3(Map* map, int x , int y, int a){
    int a2,b2,c2,d2;
    // Poulet peut aller à droite ?
    a2 = droit(map,x+1, y);
    // Poulet peut aller à gauche ?
    b2 = droit(map,x-1, y);
    // Poulet peut aller en haut ?
    c2 = droit(map,x, y+1);
    // Poulet peut aller en bas ?
    d2 = droit(map,x, y-1);
    return val(a, a2, b2, c2, d2);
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
int* IA_6(Map* map_o,int xPoulet, int yPoulet){
    // Recopier la map
    Map* map = mapCopy(map_o);
    int a1;
    int b1;
    int c1;
    int d1;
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
    Map* map2 = mapCopy(map_o);
    avancement(map2);
    if(a > 0){
        // Poulet peut aller à droite ?
        a1 = droit(map,xPoulet+2, yPoulet);
        if(a1 > 0){
            a1 = phase3(map2, xPoulet+2 , yPoulet, a1);
        }
        // Poulet peut aller à gauche ?
        b1 = droit(map,xPoulet, yPoulet);
        if(b1 > 0){
            b1 = phase3(map2, xPoulet , yPoulet, b1);
        }
        // Poulet peut aller en haut ?
        c1 = droit(map,xPoulet+1, yPoulet+1);
        if(c1 > 0){
            c1 = phase3(map2, xPoulet+1 , yPoulet+1, c1);
        }
        // Poulet peut aller en bas ?
        d1 = droit(map,xPoulet+1, yPoulet-1);
        if(d1 > 0){
            d1 = phase3(map2, xPoulet+1 , yPoulet-1, d1);
        }
        a = val(a, a1, b1, c1, d1);
    }
    if(b > 0){
        // Poulet peut aller à droite ?
        a1 = droit(map,xPoulet, yPoulet);
        if(a1 > 0){
            a1 = phase3(map2, xPoulet , yPoulet, a1);
        }
        // Poulet peut aller à gauche ?
        b1 = droit(map,xPoulet-2, yPoulet);
        if(b1 > 0){
            b1 = phase3(map2, xPoulet-2 , yPoulet, b1);
        }
        // Poulet peut aller en haut ?
        c1 = droit(map,xPoulet-1, yPoulet+1);
        if(c1 > 0){
            c1 = phase3(map2, xPoulet-1 , yPoulet+1, c1);
        }
        // Poulet peut aller en bas ?
        d1 = droit(map,xPoulet-1, yPoulet-1);
        if(d1 > 0){
            d1 = phase3(map2, xPoulet-1 , yPoulet-1, d1);
        }
        b = val(b, a1, b1, c1, d1);
    }
    if(c > 0){
        c += 1;
        // Poulet peut aller à droite ?
        a1 = droit(map,xPoulet+1, yPoulet+1);
        if(a1 > 0){
            a1 = phase3(map2, xPoulet+1 , yPoulet+1, a1);
        }
        // Poulet peut aller à gauche ?
        b1 = droit(map,xPoulet-1, yPoulet+1);
        if(b1 > 0){
            b1 = phase3(map2, xPoulet+1 , yPoulet+1, b1);
        }
        // Poulet peut aller en haut ?
        c1 = droit(map,xPoulet, yPoulet+2);
        if(c1 > 0){
            c1 = phase3(map2, xPoulet , yPoulet+2, c1);
        }
        // Poulet peut aller en bas ?
        d1 = droit(map,xPoulet, yPoulet);
        if(d1 > 0){
            d1 = phase3(map2, xPoulet , yPoulet, d1);
        }
        c = val(c, a1, b1, c1, d1);
    }
    if(d > 0){
        d -= 1;
        // Poulet peut aller à droite ?
        a1 = droit(map,xPoulet+1, yPoulet-1);
        if(a1 > 0){
            a1 = phase3(map2, xPoulet+1 , yPoulet-1, a1);
        }
        // Poulet peut aller à gauche ?
        b1 = droit(map,xPoulet-1, yPoulet-1);
        if(b1 > 0){
            b1 = phase3(map2, xPoulet-1 , yPoulet-1, b1);
        }
        // Poulet peut aller en haut ?
        c1 = droit(map,xPoulet, yPoulet);
        if(c1 > 0){
            c1 = phase3(map2, xPoulet , yPoulet, c1);
        }
        // Poulet peut aller en bas ?
        d1 = droit(map,xPoulet, yPoulet-2);
        if(d1 > 0){
            d1 = phase3(map2, xPoulet , yPoulet-2, d1);
        }
        d = val(d, a1, b1, c1, d1);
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
    removeMap(map);
    removeMap(map2);
    return coordsReturn;
}

// IA QUI ATTEND LE MEILLEUR MOMENT POUR COMMENCER A AVANCER EN SIMULANT CE QU'IL SE PASSERAIT SI ELLE AVANCAIT
int* IA_7(Map* map,int xPoulet, int yPoulet){
    Map * mapfront = mapY(map,yPoulet);
    if(mapfront->lane->type != 'p' ||mapfront->lane->type !='l' || mapfront->next->lane->type=='p'|| mapfront->next->lane->type=='l'){
        return IA_5(map,xPoulet,yPoulet);
    }
    else{
        int* sortie = malloc(sizeof(int)*2);
        sortie[0] = xPoulet;
        sortie[1] = yPoulet +1;
        mapfront = mapCopy(mapfront);
        int iter = 0;
        int x =0;
        int y = 0;
        while(mapfront->next != NULL && iter != 500){
            iter++;
            int* sortie = (IA_5(map,xPoulet,yPoulet));
            if(sortie[1] != y){
            mapfront = mapfront->next; //Si l'IA5 nous ferait avancer, c'est que tout va bien
            updateMap(mapfront,TEMPSREFLEXIONIA7);
            y++;
            }

            else{// Si on avance pas, est ce que cela nous tuerais ?
                x = sortie[0];
                updateMap(mapfront,TEMPSREFLEXIONIA7);
                if(death(mapfront,x,y)){ //Si oui alors mieux vaut ne pas avancer du tout
                sortie[0] = xPoulet;
                sortie[1] = yPoulet;
                    break; 
                } 
            }
            if(mapfront->lane->type == 'p'){
                break;
            }
        }
        if(iter < 499){ //Si le problème n'est pas qu'il a réfléchit trop longtemps, alors il ne faut pas bouger, le temps
        //que le fond défile.
            sortie[1] = yPoulet;
        }
        removeMap(mapfront);
        return sortie;
    }

}

int* IA_8(Map* map,int xPoulet, int yPoulet){
    return dijkstra(map, xPoulet, yPoulet);
}

int* update_IA(Poulet** liste_poulet, int* liste_IA, int len, Map* map){
    for(int i = 0; i<len;i++){
        Poulet* p = liste_poulet[i];
        int num = liste_IA[i];
        int x = p->tile;
        Map* parcours = map;
        int y = 0;
        int* out = malloc(sizeof(int)*len);
        while(parcours != NULL){
            if(parcours->lane == p->lane){
                break;
            }
            parcours = parcours->next;
            y++;
        }
        int * sortie;
        switch (num){
            case 1:
                sortie = IA_1(map,x,y);
                break;
            case 2:
                sortie = IA_2(map,x,y);
                break;
            case 3:
                sortie = IA_3(map,x,y);
                break;
            case 4:
                sortie = IA_4(map,x,y);
                break;
            case 5:
                sortie = IA_5(map,x,y);
                break;
            case 6:
                sortie = IA_6(map,x,y);
                break;
            case 7:
                sortie = IA_7(map,x,y);
                break;
            case 8:
                sortie = IA_8(map,x,y);
                break;
        }
        if(sortie[0] == x+1){
            out[i] =3;
            move_right(p);
        }
        if(sortie[0] == x-1){
            out[i] =2;
            move_left(p);
        }
        if(sortie[1] == y+1){
            out[i] =1;
            move_up(p,laneY(map,y+1));
        }
        if(sortie[1] == y-1){
            out[i] =0;
            move_up(p,laneY(map,y-1));
        }
    }
    return out;
}
