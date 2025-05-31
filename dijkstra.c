#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "lanes.h"
#include "dijkstra.h"
//Crée un cell_dijkstra, la structure de donnée utilisée pour facilité l'algorithme
cell_dijkstra* create_cell(int x, int y, int prio, cell_dijkstra* pre, bool vu){
    cell_dijkstra* cell= malloc(sizeof(cell_dijkstra));
    cell->x = x;
    cell->y = y;
    cell->prio = prio;
    cell->pre = pre;
    cell->vu = vu;
    return cell;
}

//Regarde si la cell x,y de la map map amène à la mort
bool death(Map* map, int x,int y){
    int t = x;
    x = x*10;
    Lane* lane = laneY(map,y);
    // Vérifie si le poulet est sorti à droite ou à gauche de la map (il ne peut sortir qu'à cause d'un rondin)
    if(x < 30 || x > 110){
        return true;
    }
    // Vérifie que le poulet n'est pas en dessous d'une voiture
    if(lane->type == 'r'){
        float* tab = lane->coords;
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
    }
    else if(lane->type== 'b'){ // Vérifie que le poulet ne saute pas dans l'eau en ratant un rondin
        float* tab = lane->coords;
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
        if(!obstacle[t]){
            return true;
        }
    }
    // Vérifie que le poulet ne se prend pas un train
    else if(lane->type == 't'){
        if(lane->coords[0] >= 0.){ //! INCORRECT
            return true;
        }
    }
    else if(lane->type == 'p'){
        if(lane->obstacle[t]){
            return true; //LE POULET NE PEUT PAS ETRE DANS UN ARBRE
        }
    }
return false;
}

//Donne la cell la plus prioritaire du tableau, et la marque
cell_dijkstra* cell_prio(cell_dijkstra** tab, int* index){
    int min = INF;
    cell_dijkstra* sortie;
    for(int i = 0; i<= *index;i++){
        if(tab[i]->prio < min && !(tab[i]->vu)){
            sortie = tab[i];
            min = sortie->prio;
        }
    }
    sortie->vu = true; // On ne reprendra jamais la cell
    return sortie;
}

//Empile les futurs voisins de cell_dijkstra, ou met leur distance à jour.
void empilage(cell_dijkstra** tab, int* index, cell_dijkstra* parcours,Map* map){
    bool seen_up = false;
    bool seen_right = false;
    bool seen_left = false; 
    // On met a jour les distances dans le tableau :)
    for(int i=0; i<= *index; i++){
        cell_dijkstra* cell = tab[i];
        int cell_x = cell->x;
        int cell_y = cell->y;
        if((cell_x == parcours->x + 1 && cell_y == parcours->y)){
            seen_right = true;
            if(cell->prio > parcours->prio && parcours-> prio <INF){
                cell->prio = parcours->prio + 1;
            }
        }
        if((cell_x == parcours->x - 1 && cell_y == parcours->y)){
            seen_left = true;
            if(cell->prio > parcours->prio && parcours-> prio <INF){
                cell->prio = parcours->prio + 1;
            }
        }
        if((cell_y == parcours->y +1 && cell_x == parcours->x)){
            seen_up = true;
            if(cell->prio > parcours->prio && parcours-> prio <INF){
                cell->prio = parcours->prio +1;
            }
        }
    }
    // Maintenant on empile les nouvelles cells
    if(!seen_up){
        *index = *index +1;
        if(death(map,parcours->x,parcours->y +1)){
            tab[*index] =create_cell(parcours->x,parcours->y+1, INF, parcours,false);
        }
        else{
            tab[*index] =create_cell(parcours->x,parcours->y+1, parcours->prio +1, parcours,false);
        }

    }
    if(!seen_left){
        *index = *index +1;
        if(death(map,parcours->x -1,parcours->y)){
            tab[*index] =create_cell(parcours->x-1,parcours->y, INF, parcours,false);
        }
        else{
            tab[*index] =create_cell(parcours->x-1,parcours->y, parcours->prio +1, parcours,false);
        }

    }
    if(!seen_right){
        *index = *index +1;
        if(death(map,parcours->x+1,parcours->y)){
            tab[*index] =create_cell(parcours->x+1,parcours->y, INF, parcours,false);
        }
    }
    else{
            tab[*index] =create_cell(parcours->x+1,parcours->y, parcours->prio +1, parcours,false);
    }
}

// Algorithme de dijkstra adapté au Crossy Road
int* dijkstra (Map* map, int Xpoulet, int Ypoulet){
    int* coordsReturn = malloc(sizeof(int)*2);

    // L'IA ne sera pas capable de revenir en arrière, on prendra donc la lane a partir de Y.
    map = mapY(map,Ypoulet);
    Map* copy = mapCopy(map);
    Map* mapparcour = copy;
    int newYpoulet = 0;
    int yObjectif = 0;

    //Il nous faut maintenant définir un objectif pour l'algorithme de dijkstra, le but sera d'atteindre une prairie sécurisée.
    // * Durant le parcours, lorsque j'aurais la fonction pour copier la map, on updatera la map de tempsreflexionIA a chaque itération de parcours 
    //Pour éviter que le poulet reste coincé, on veut arriver à la FIN de la prochaine prairie sécurisé.
    //! IL N'EN ONT PEUT ETRE PAS L'AIR MAIS CES TROIS WHILE SONT UTILE, MERCI DE NE PAS LES SUPPRIMER.
    while(mapparcour != NULL && mapparcour->lane->type == 'p'){
        updateMap(mapparcour,TEMPSREFLEXIONIA8*1.25);// Je pars du principe que le poulet tourne qu'une seule fois sur 4 en moyenne
        mapparcour =mapparcour->next;
        yObjectif++;
    }
    if(mapparcour == NULL){ // ? Cas où le poulet est trop avancé pour voir la prochaine prairie : il attend.
            coordsReturn[0] = Xpoulet;
            coordsReturn[1] = Ypoulet;
            removeMap(copy);
            return coordsReturn;
        }
    while(mapparcour != NULL && mapparcour->lane->type != 'p'){
        updateMap(mapparcour,TEMPSREFLEXIONIA8*1.25);// Je pars du principe que le poulet tourne qu'une seule fois sur 4 en moyenne
        mapparcour =mapparcour->next;
        yObjectif++;
    }
    if(mapparcour == NULL){ // ? Cas où le poulet est trop avancé pour voir la prochaine prairie : il attend.
            coordsReturn[0] = Xpoulet;
            coordsReturn[1] = Ypoulet;
            removeMap(copy);
            return coordsReturn;
        }
    while(mapparcour != NULL && mapparcour->lane->type == 'p'){
        updateMap(mapparcour,TEMPSREFLEXIONIA8*1.25);// Je pars du principe que le poulet tourne qu'une seule fois sur 4 en moyenne
        mapparcour =mapparcour->next;
        yObjectif++;
    }
    if(mapparcour == NULL){ // ? Cas où le poulet est trop avancé pour voir la prochaine prairie : il attend.
            coordsReturn[0] = Xpoulet;
            coordsReturn[1] = Ypoulet;
            removeMap(copy);
            return coordsReturn;
        }

    //Maintenant, il va nous falloir faire dijkstra

    //dijkstra se présente en 3 étape :
    //On prend la cell la plus haute de notre file de priorité
    //On empile toutes les autres cell voisine, ou on met à jour leur distance, et la cell qui leur permet d'accomplir cette distance
    //On jette la cell,

    // * Pour pouvoir faire notre algorithme correctement, nous allons utiliser un tableau dont les éléments sont de la forme:
    //* [x,y,prio,pre,vu]
    //* pour simplifier cela nous allons utiliser la structure cell_dijkstra

    cell_dijkstra** tab = malloc(sizeof(cell_dijkstra*)*MAXRECHERCHE);
    int* index = malloc(sizeof(int)); //? Indice de la première place libre du tableau.
    *index = 0;
    tab[0] = create_cell(Xpoulet,newYpoulet,0,NULL, false);
    cell_dijkstra* parcours = cell_prio(tab, index);
    while(parcours->y != yObjectif){ //Les étapes de la boulce principale de l'algorithme
        empilage(tab,index,parcours,mapparcour);
        cell_dijkstra* parcours = cell_prio(tab, index);
    }
    
    // On parcours maintenant le parcours en arrière pour trouver le premier coup de ce chemin optimal
    cell_dijkstra* next = parcours->pre;
    while(next->y != newYpoulet){
        parcours = next;
        next = parcours->pre;
    }
    int* sortie = malloc(sizeof(int)*2);
    sortie[0] = parcours->x;
    sortie[1] = parcours->y + Ypoulet;
    removeMap(copy);
    // On renvoie les coordonnées de ce coup
    return sortie;
}
