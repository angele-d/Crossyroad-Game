
int* dijkstra (Map* map, int Xpoulet, int Ypoulet){
    int* coordsReturn = malloc(sizeof(int)*2);

    // L'IA ne sera pas capable de revenir en arrière, on prendra donc la lane a partir de Y.
    Map* map = mapY(map,Ypoulet);
    Ypoulet = 0;
    //Il nous faut maintenant définir un objectif pour l'algorithme de dijkstra, le but sera d'atteindre une prairie sécurisée.

    

}