case_dijkstra* case_prio(case_dijkstra** tab, int* index){
    int min = 10000;
    case_dijkstra* sortie;
    for(int i = 0; i<= *index,i++){
        if(tab[i]->prio < min && !(tab[i]->vu)){
            sortie = tab[i];
            min = sortie->prio;
        }
    }
    return sortie;
}

int* dijkstra (Map* map, int Xpoulet, int Ypoulet){
    int* coordsReturn = malloc(sizeof(int)*2);

    // L'IA ne sera pas capable de revenir en arrière, on prendra donc la lane a partir de Y.
    Map* map = mapY(map,Ypoulet);
    int newYpoulet = 0;
    Map* mapparcour = map;

    //Il nous faut maintenant définir un objectif pour l'algorithme de dijkstra, le but sera d'atteindre une prairie sécurisée.
    //! Pour l'instant, on suppose qu'il y a au moins une prairie après le poulet dans la map
    // * Durant le parcours, lorsque j'aurais la fonction pour copier la map, on updatera la map de tempsreflexionIA a chaque itération de parcours 
    while(mapparcour->lane->type == 'p'){
        mapparcour = mapparcour->next;
    }
    while(mapparcour->lane->type != 'p'){
        mapparcour = mapparcour->next;
    }
    //Pour éviter que le poulet reste coincé, on veut arriver à la FIN de la prochaine prairie sécurisé.
    while(mapparcour->next->lane->type == 'p'){
        mapparcour =mapparcour->next;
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

    tab[0] = malloc(sizeof(case_dijkstra));
    tab[0]->x = xPoulet;
    tab[0]->y = newYpoulet;
    tab[0]->prio = 0;
    tab[0]->pre = NULL;
    tab[0]->vu = false;

    

    

}