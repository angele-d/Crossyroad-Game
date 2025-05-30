#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "lanes.h"

//Crée un case_dijkstra, la structure de donnée utilisée pour facilité l'algorithme
case_dijkstra* create_case(int x, int y, int prio, case_dijkstra* pre, bool vu){
    case_dijkstra* case= malloc(sizeof(case_dijkstra));
    case->x = x;
    case->y = y;
    case->prio = prio;
    case->pre = pre;
    case->vu = vu;
    return case;
}

//Regarde si la case x,y de la map map amène à la mort
bool death(map* map, x,y){
    x = x*10;
    Lane* lane = laneY(map,y);
    // Vérifie si le poulet est sorti à droite ou à gauche de la map (il ne peut sortir qu'à cause d'un rondin)
    if(x < 30 || x > 110){
        return true;
    }
    // Vérifie que le poulet n'est pas en dessous d'une voiture
    if(lane->type == 'r'){
        bool* tab = lane->coords;
        int len = lane->lenObstacle;
        for(int i = 0; i< 15; i++){
            if(tab[i] != -1.){
                // Si représentation change en fonction du sens de la voiture
                if(lane->direction){
                    // Vérifie s'il y a une collision poulet/voiture
                    if(x < tab[i] && x > (tab[i] -10*len)){
                    return true;
                }
                }
                else{
                    if(x > tab[i] && x < (tab[i] -10*len)){
                    return true;
                }
                
            }
        }
    }
    // Vérifie que le poulet ne saute pas dans l'eau en ratant un rondin
    else if(lane->type== 'b'){
        bool* tab = lane->coords;
        int len = lane->lenObstacle;
        int mort = 0;
        for(int i = 0; i< 15; i++){
            if(tab[i] != -1.){
                // Si représentation change en fonction du sens du rondin
                if(lane->direction){
                // Regarde si il existe un rondin où le poulet est dessus
                    if(x < tab[i] && x > (tab[i] -10*len)){
                        mort=1;
                    }
                }
                else{
                    if(x > tab[i] && x < (tab[i] -10*len)){
                        mort=1;
                    }
                }
                
            }
        }
        // S'il n'y a pas de rondins
        if(mort==0){
            return true;
        }
    }
    // Vérifie que le poulet va sur un lilypad et pas dans l'eau
    else if(lane->type == 'l'){
        bool* obstacle = lane->obstacle;
        if(!obstacle[poulet->tile]){
            return true;
        }
    }
    // Vérifie que le poulet ne se prend pas un train
    else if(lane->type == 't'){
        if(lane->coords[0] >= 0.){
            return true;
        }
    }
}
return false;
}

//Donne la case la plus prioritaire du tableau, et la marque
case_dijkstra* case_prio(case_dijkstra** tab, int* index){
    int min = INF;
    case_dijkstra* sortie;
    for(int i = 0; i<= *index,i++){
        if(tab[i]->prio < min && !(tab[i]->vu)){
            sortie = tab[i];
            min = sortie->prio;
        }
    }
    sortie->vu = true; // On ne reprendra jamais la case
    return sortie;
}

//Empile les futurs voisins de case_dijkstra, ou met leur distance à jour.
void empilage(case_dijkstra** tab, int* index, case_dijkstra* parcours,map* map){
    bool seen_up = false;
    bool seen_right = false;
    bool seen_left = false; 
    // On met a jour les distances dans le tableau :)
    for(int i=0; i<= *index; i++){
        case_dijkstra* case = tab[i];
        int case_x = case->x;
        int case_y = case->y;
        if((case_x == parcours->x + 1 && case_y == parcours->y)){
            seen_right = true;
            if(case->prio > parcours->prio && parcours-> prio <INF){
                case->prio = parcours->prio + 1;
            }
        }
        if((case_x == parcours->x - 1 && case_y == parcours->y)){
            seen_left = true;
            if(case->prio > parcours->prio && parcours-> prio <INF){
                case->prio = parcours->prio + 1;
            }
        }
        if((case_y == parcours->y +1 && case_x == parcours->x)){
            seen_up = true;
            if(case->prio > parcours->prio && parcours-> prio <INF){
                case->prio = parcours->prio +1;
            }
        }
    }
    // Maintenant on empile les nouvelles cases
    if(!seen_up){
        *i = *i +1;
        if(death(map,parcours->x,parcours->y +1)){
            tab[*i] =create_case(parcours->x,parcours->y+1, INF, parcours,false);
        }
        else{
            tab[*i] =create_case(parcours->x,parcours->y+1, parcours->prio +1, parcours,false);
        }

    }
    if(!seen_left){
        *i = *i +1;
        if(death(map,parcours->x -1,parcours->y)){
            tab[*i] =create_case(parcours->x-1,parcours->y, INF, parcours,false);
        }
        else{
            tab[*i] =create_case(parcours->x-1,parcours->y, parcours->prio +1, parcours,false);
        }

    }
    if(!seen_right){
        *i = *i +1;
        if(death(map,parcours->x+1,parcours->y)){
            tab[*i] =create_case(parcours->x+1,parcours->y, INF, parcours,false);
        }
    }
    else{
            tab[*i] =create_case(parcours->x+1,parcours->y, parcours->prio +1, parcours,false);
    }
}

// Algorithme de dijkstra adapté au Crossy Road
int* dijkstra (Map* map, int Xpoulet, int Ypoulet){
    int* coordsReturn = malloc(sizeof(int)*2);

    // L'IA ne sera pas capable de revenir en arrière, on prendra donc la lane a partir de Y.
    Map* map = mapY(map,Ypoulet);
    map = mapCopy(map);
    int newYpoulet = 0;
    int yObjectif = 0;
    Map* mapparcour = map;

    //Il nous faut maintenant définir un objectif pour l'algorithme de dijkstra, le but sera d'atteindre une prairie sécurisée.
    // * Durant le parcours, lorsque j'aurais la fonction pour copier la map, on updatera la map de tempsreflexionIA a chaque itération de parcours 
    //Pour éviter que le poulet reste coincé, on veut arriver à la FIN de la prochaine prairie sécurisé.
    while(mapparcour->next->lane->type == 'p'){
        mapparcour =mapparcour->next;
        updateMap(mapparcour(TEMPSREFLEXIONIA8*1.25));
        yObjectif++
        if(mapparcour == NULL){ // ? Cas où le poulet est trop avancé pour voir la prochaine prairie : il attend.
            coordsReturn[0] = Xpoulet;
            coordsReturn[1] = Ypoulet;
            return coordsReturn;
        }
    }
    laneObjectif = mapparcour->lane;

    //Maintenant, il va nous falloir faire dijkstra

    //dijkstra se présente en 3 étape :
    //On prend la case la plus haute de notre file de priorité
    //On empile toutes les autres case voisine, ou on met à jour leur distance, et la case qui leur permet d'accomplir cette distance
    //On jette la case,

    // * Pour pouvoir faire notre algorithme correctement, nous allons utiliser un tableau dont les éléments sont de la forme:
    //* [x,y,prio,pre,vu]
    //* pour simplifier cela nous allons utiliser la structure case_dijkstra

    case_dijkstra** tab = malloc(sizeof(case_dijkstra*)*MAXRECHERCHE);
    int* index = malloc(sizeof(int)); //? Indice de la première place libre du tableau.
    *int = 0;
    tab[0] = create_case(Xpoulet,newYpoulet,0,NULL, false);
    case_dijkstra* parcours = case_prio(tab, index);
    while(parcours->y != yObjectif){ //Les étapes de la boulce principale de l'algorithme
        empilage(tab,index,parcours,mapparcour);
        case_dijkstra* parcours = case_prio(tab, index);
    }
    
    // On parcours maintenant le parcours en arrière pour trouver le premier coup de ce chemin optimal
    case_dijkstra* next = parcours->pre;
    while(next->y != newYpoulet){
        parcours = next;
        next = parcours->pre;
    }
    int* sortie = malloc(sizeof(int)*2);
    sortie[0] = parcours->x;
    sortie[1] = parcours->y + Ypoulet;
    // On renvoie les coordonnées de ce coup
    return sortie;
}