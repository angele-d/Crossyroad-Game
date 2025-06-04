#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "lanes.h"
#include "IA.h"
#include "jeu.h"

void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture){
    // Créer un rectangle pour mettre l'image du fond dedans
    SDL_Rect rect = {2500+1500+i-j*270-(15-j)*135,-100-700+500-i-(15-j)*90,3000,3000};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
}

int* sens_dep(int sens,int bond, int* coord){
    switch (sens){
        case 1:
            // printf("Flèche droite pressée\n");
            *coord += bond*2;
            *(coord+1) += bond;
            break;
        case 2:
            // printf("Flèche gauche pressée\n");
            *coord -= bond*2;
            *(coord+1) -= bond;
            break;
        case 3:
            // printf("Flèche haut pressée\n");
            *coord += bond*2;
            *(coord+1) -= bond;
            break;
        case 4:
            // printf("Flèche bas pressée\n");
            *coord -= bond*2;
            *(coord+1) += bond;
            break;
        default:
            break;
        }
    return coord;
}

int* deplacement(SDL_Renderer *renderer, int sens, int* coord,SDL_Texture *cuisse, int orientationPoulet, SDL_Texture* spriteTexture){
    //longueur du saut du poulet
    int bond = 37;
    coord = sens_dep(sens,bond, coord);
    int offsetY = orientationPoulet + 4;
    int offsetX;
    SDL_Rect cuisse_rect = {*coord,*(coord+1),360,540};
    switch(*(coord+2)){
        //case en fonction du stade du saut où on est ?
        case 1:
            offsetX = 0;
            *(coord+2) = 2;
            break;
        case 2:
            offsetX = 1;
            *(coord+2) = 3;     
            break; 
        case 3:
            offsetX = 2;
            *(coord+2) = 4;
            break;
        case 4:
            offsetX = 3;
            *(coord+2) = 5;
            break;
        case 5:
            offsetX = 4;
            *(coord+2) = 6;
            break;
        case 6:
            offsetX = 5;
            *(coord+2) = 1;
            break;
        default:
            break;
    }
    SDL_Rect spriteRect = {.x = offsetX*SPRITEWIDTH, .y = offsetY*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
    SDL_RenderCopy(renderer, spriteTexture, &spriteRect, &cuisse_rect);
    return coord;
}

int* mainGame(SDL_Window* window, SDL_Renderer* renderer, int* choix, int* result,int purchasedIA[]){// c'est un tableau qui te donne le nombre d'IA par type (il y a 8 cases)
    char biome = 'p'; //par défaut on est en biome prairie
    int coin = 0;
    int quitter = 0;
    int score = 0;
    int enArrière = 0;
    //On prépare les IA.
    int nb_IA = 0;
    for(int i = 0;i<8;i++){
        nb_IA = nb_IA+purchasedIA[i];
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        fprintf(stderr, "Erreur SDL_mixer : %s\n", Mix_GetError());
        goto Quit;
    }
    srand(time(NULL));
    // Créer ce qui va nous permettre de dessiner et d'agir sur la fenêtre
    Mix_Chunk *map_son = NULL;
    switch(*choix){
        case 1:
            map_son = Mix_LoadWAV("Musique/map1.wav");
            biome = 'p'; //biome prairie
            break;
        case 2:
            map_son = Mix_LoadWAV("Musique/map2.wav");
            biome = 'd'; //biome desert
            break;
        case 3:
            map_son = Mix_LoadWAV("Musique/map3.wav");
            biome = 'r'; //biome rose
            break;
        default:
            break;
    }
    Mix_Chunk *poulet_son = NULL;
    switch(*(choix+1)){
        case 1:
            poulet_son = Mix_LoadWAV("Musique/boing1.wav");
            break;
        case 2:
            poulet_son = Mix_LoadWAV("Musique/boing2.wav");
            break;
        case 3:
            poulet_son = Mix_LoadWAV("Musique/boing3.wav");
            break;
        default:
            break;
    }
    Mix_Volume(-1, MIX_MAX_VOLUME);
    Mix_PlayChannel(-1, map_son, -1);

    //Recupération de la sprite sheet du poulet

    SDL_Surface *spriteSurfacePoulet = IMG_Load("sprites/poulet/poulet_spritesheet.png");
    if (!spriteSurfacePoulet) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite poulet : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet);
    if (!spriteTexture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite texture poulet : %s", IMG_GetError());
        goto Quit;
    }

    SDL_FreeSurface(spriteSurfacePoulet);

    //Recupération de la sprite sheet des poulets

    SDL_Surface *spriteSurfacePoulet1 = IMG_Load("sprites/poulet/poulet_spritesheet_IA1.png");
    if (!spriteSurfacePoulet1) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite_sheet : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture1 = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet1);
    if (!spriteTexture1) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite_sheet texture : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Surface *spriteSurfacePoulet2 = IMG_Load("sprites/poulet/poulet_spritesheet_IA2.png");
    if (!spriteSurfacePoulet2) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture2 = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet2);
    if (!spriteTexture2) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Surface *spriteSurfacePoulet3 = IMG_Load("sprites/poulet/poulet_spritesheet_IA3.png");
    if (!spriteSurfacePoulet3) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture3 = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet3);
    if (!spriteTexture3) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Surface *spriteSurfacePoulet4 = IMG_Load("sprites/poulet/poulet_spritesheet_IA4.png");
    if (!spriteSurfacePoulet4) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture4 = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet4);
    if (!spriteTexture4) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Surface *spriteSurfacePoulet5 = IMG_Load("sprites/poulet/poulet_spritesheet_IA5.png");
    if (!spriteSurfacePoulet5) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture5 = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet5);
    if (!spriteTexture5) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Surface *spriteSurfacePoulet6 = IMG_Load("sprites/poulet/poulet_spritesheet_IA6.png");
    if (!spriteSurfacePoulet6) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture6 = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet6);
    if (!spriteTexture6) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Surface *spriteSurfacePoulet7 = IMG_Load("sprites/poulet/poulet_spritesheet_IA7.png");
    if (!spriteSurfacePoulet7) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture7 = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet7);
    if (!spriteTexture7) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Surface *spriteSurfacePoulet8 = IMG_Load("sprites/poulet/poulet_spritesheet_IA8.png");
    if (!spriteSurfacePoulet8) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteTexture8 = SDL_CreateTextureFromSurface(renderer, spriteSurfacePoulet8);
    if (!spriteTexture8) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite IA : %s", IMG_GetError());
        goto Quit;
    }

    SDL_FreeSurface(spriteSurfacePoulet1);
    SDL_FreeSurface(spriteSurfacePoulet2);
    SDL_FreeSurface(spriteSurfacePoulet3);
    SDL_FreeSurface(spriteSurfacePoulet4);
    SDL_FreeSurface(spriteSurfacePoulet5);
    SDL_FreeSurface(spriteSurfacePoulet6);
    SDL_FreeSurface(spriteSurfacePoulet7);
    SDL_FreeSurface(spriteSurfacePoulet8);

    //recupération de la spritesheet du fond
    SDL_Surface *spriteSurfaceDecor;
    if(biome == 'p'){
        spriteSurfaceDecor = IMG_Load("sprites/biome prairie/spritesheet_prairie.png");
    }
    else{
        if(biome == 'r'){
            spriteSurfaceDecor = IMG_Load("sprites/biome rose/spritesheet_rose.png");
        }
        else{
            spriteSurfaceDecor = IMG_Load("sprites/biome desert/spritesheet_desert.png");
        }
    }
    
    if (!spriteSurfaceDecor) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite surface : %s", IMG_GetError());
        goto Quit;
    }

    SDL_Texture *spriteDecor = SDL_CreateTextureFromSurface(renderer, spriteSurfaceDecor);
    if (!spriteDecor) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement sprite texture : %s", IMG_GetError());
        goto Quit;
    }

    SDL_FreeSurface(spriteSurfaceDecor);

    // importation des autres texture autre que les tuiles :
    SDL_Texture* texture_rondin1;
    SDL_Texture* texture_rondin2;
    SDL_Texture* texture_rondin3;
    if(biome == 'r'){
        texture_rondin1 = IMG_LoadTexture(renderer, "sprites/biome rose/rondins.png");
        texture_rondin2 = IMG_LoadTexture(renderer, "sprites/biome rose/rondins2.png");
        texture_rondin3 = IMG_LoadTexture(renderer, "sprites/biome rose/rondins3.png");
    }
    else{
        if(biome == 'p'){
            texture_rondin1 = IMG_LoadTexture(renderer, "sprites/biome prairie/rondins.png");
            texture_rondin2 = IMG_LoadTexture(renderer, "sprites/biome prairie/rondins2.png");
            texture_rondin3 = IMG_LoadTexture(renderer, "sprites/biome prairie/rondins3.png");
        }
        else{
            texture_rondin1 = IMG_LoadTexture(renderer, "sprites/biome desert/rondins.png");
            texture_rondin2 = IMG_LoadTexture(renderer, "sprites/biome desert/rondins2.png");
            texture_rondin3 = IMG_LoadTexture(renderer, "sprites/biome desert/rondins3.png");
        }
    }

    SDL_Texture* texture_voiture1_av = IMG_LoadTexture(renderer, "sprites/voiture.png");
    SDL_Texture* texture_voiture2_av = IMG_LoadTexture(renderer, "sprites/voiture2.png");
    SDL_Texture* texture_voiture1_ar = IMG_LoadTexture(renderer, "sprites/voiturearriere.png");
    SDL_Texture* texture_voiture2_ar = IMG_LoadTexture(renderer, "sprites/voiture2arriere.png");
    SDL_Texture* texture_camion_av = IMG_LoadTexture(renderer, "sprites/camion.png");
    SDL_Texture* texture_camion_ar = IMG_LoadTexture(renderer, "sprites/camion_gauche.png");
    SDL_Texture* texture_wagon = IMG_LoadTexture(renderer, "sprites/train.png");
    SDL_Texture* texture_piece = IMG_LoadTexture(renderer, "sprites/piece.png");


    SDL_Rect cuisse_rect = {-200,-200,360,540};
    SDL_Event event;
    SDL_bool leavePage = SDL_FALSE;
    int i=300;//scrolling vertical, défilement standard
    int r=0; // scrolling horizontal, défilement sur les rondins
    bool pouletSurRondin = false;

    // Coordonnées du poulet initiales
    // int coord_poulet[] = {350, 300, 0};

    Lane* lane;
    Map* map = startMap(17);
    TabVisu* tab = createVisu();
    tab = genereTabVisuMap(map, tab);
    int routeEnCours = 0;

    Lane* laneSuivante;
    int* tabVisuInt;
    char nextLaneType;

    int direction_obstacles;
    bool trainEnCours = false;
    int trainDirection = 0;
    int coordTrain = 0;

    // pour gestion affichage poulet
    int numLanePoulet = 10;
    int numTilePoulet = 7;
    bool pouletSurLane = false;

    //pour gestion sprite sheet
    int offsetX = 0;
    int offsetY =0;
    int delais = 1;
    int orientationPoulet = 0; // 0 = vers l'arrière, 1 = vers l'avant, 2 = vers la gauche, 3 = vers la droite (en fonction de la spritesheet)

    Poulet* poulet = createPoulet(laneY(map, 10));

    Poulet** list_IA = malloc(sizeof(Poulet*)*nb_IA);
    int* num_IA = malloc(sizeof(int)*nb_IA);
    int k = 0;
    for(int i=0;i<8;i++){
        for(int j=0;j<purchasedIA[i];j++){
            list_IA[k] = createPoulet(laneY(map,10));
            num_IA[k] = i;
            k++;
        }
    }

    int delaisIA = 0 ; //delais pour les mouvements des IA
    
    //list_IA est la liste des poulet IA, type POULET*

    int constanteTime= 10; // à trouver par tatonnement parcequ'on tatonne pas assez ici visiblement
    int time = 200;
    float timeA;
    float timeB;

    while(!leavePage){
        //timeA = clock_gettime();
        // Nettoie la page avant de faire apparaître le reste
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        

        if(i<=228){
            // on re-génère la map en faisant bouger toutes les lanes d'un cran, et en en ajoutant une
            nextLaneType = laneProba(map);
            removeLaneFromMap(map);
            switch (nextLaneType){
                case 'p':
                    map = addLaneToMap(map,generePrairie(map,0));
                    break;
                case 'r':
                    map = addLaneToMap(map,genereRoute(map));
                    break;
                case 'l':
                    map = addLaneToMap(map,genereRivièreLylipad(map));
                    break;
                case 'b':
                    Lane* laneInt = genereRondins(map);
                    while(laneInt->lenObstacle == 1){
                        free(laneInt);
                        laneInt = genereRondins(map);
                    }
                    map = addLaneToMap(map,laneInt);
                    coordsToObstacle(laneY(map, 1));
                    break;
                case 't':
                    map = addLaneToMap(map,genereTrain());
                    map -> lane -> timer = 5;
                    break;    
                default:
                    break;
            }
            tab = majTabVisu(tab, map->lane);
            i=300;
            numLanePoulet ++;
        }
        // Céer les multiples bandes de la map

        for(int j=0;j<17;j++){
            lane = laneY(map, j); // doit prendre la j-ième lane de la map
            tabVisuInt = TabVisuY(tab, j);
            if(j==numLanePoulet){
                pouletSurLane = true;
            }
            switch(lane->type){
                case('p'):
                    if(pouletSurLane){
                        pouletSurRondin=false;
                    }
                    delais = laneSdlHerbe(renderer, i, j, spriteDecor, tabVisuInt, pouletSurLane, poulet->tile ,texture_piece, lane->coin, offsetX, spriteTexture, delais, orientationPoulet, coin,list_IA, nb_IA, num_IA, spriteTexture1, spriteTexture2, spriteTexture3, spriteTexture4, spriteTexture5, spriteTexture6, spriteTexture7, spriteTexture8);
                    break;
                case('t'):
                    if(pouletSurLane){
                        pouletSurRondin=false;
                    }
                    delais = laneSdlTrain(renderer, i, j, spriteDecor, pouletSurLane, poulet->tile, texture_piece, lane->coin, offsetX, spriteTexture, delais, orientationPoulet, coin, list_IA, nb_IA, num_IA, spriteTexture1, spriteTexture2, spriteTexture3, spriteTexture4, spriteTexture5, spriteTexture6, spriteTexture7, spriteTexture8);
                    if(trainEnCours){
                        genereSdlTrain(renderer, texture_wagon, i, j, coordTrain);
                        if(trainDirection == 0 ){
                            coordTrain --;
                        }
                        else{
                            coordTrain ++;
                        }
                        if(coordTrain==0 || coordTrain==150){
                            //fin du passage du train
                            trainEnCours=false;
                        }
                    }
                    else{
                        if(lane -> timer <= 1500){
                            trainDirection = randomNb(2);
                            if (trainDirection == 0){
                                //le train va vers la gauche
                                coordTrain = 150;
                            }
                            else{
                                coordTrain = 0;
                            }
                            genereSdlTrain(renderer, texture_wagon, i, j, coordTrain);
                            trainEnCours = true;
                            if(trainDirection == 0 ){
                                coordTrain --;
                            }
                            else{
                                coordTrain ++;
                            }
                        }
                    }
                    break;
                case('l'):
                    if(pouletSurLane){
                        pouletSurRondin=false;
                    }
                    delais = laneSdlRiviereLylipad(renderer ,i , j, spriteDecor,lane, pouletSurLane, poulet->tile, texture_piece, lane->coin, offsetX, spriteTexture, delais, orientationPoulet, coin,list_IA, nb_IA, num_IA, spriteTexture1, spriteTexture2, spriteTexture3, spriteTexture4, spriteTexture5, spriteTexture6, spriteTexture7, spriteTexture8);
                    break;
                case('r'): 
                    if(pouletSurLane){
                        pouletSurRondin=false;
                    }
                    coordsToObstacle(lane);
                    laneSuivante = laneY(map, j-1);
                    if(laneSuivante->type != 'r'){
                        if(routeEnCours==0){
                            // Aucune route n'est encore commencé, donc on est sur une route unique
                            delais = lanesSdlRouteSimple(renderer, i, j, spriteDecor, 2, 3, pouletSurLane, poulet->tile, texture_piece, lane->coin, offsetX, spriteTexture, delais, orientationPoulet, coin,list_IA, nb_IA, num_IA, spriteTexture1, spriteTexture2, spriteTexture3, spriteTexture4, spriteTexture5, spriteTexture6, spriteTexture7, spriteTexture8);
                            routeEnCours=0;
                        }
                        else{
                            // fin de route
                            delais = lanesSdlRouteSimple(renderer, i, j, spriteDecor, 3, 3, pouletSurLane, poulet->tile, texture_piece, lane->coin, offsetX, spriteTexture, delais, orientationPoulet, coin,list_IA, nb_IA, num_IA, spriteTexture1, spriteTexture2, spriteTexture3, spriteTexture4, spriteTexture5, spriteTexture6, spriteTexture7, spriteTexture8);
                            routeEnCours=0; // on indique qu'on arrête la route
                        }
                    }
                    else{
                        if(routeEnCours==0){
                            // début de route
                            delais = lanesSdlRouteSimple(renderer, i, j, spriteDecor, 1, 2, pouletSurLane, poulet->tile, texture_piece, lane->coin, offsetX, spriteTexture, delais, orientationPoulet, coin,list_IA, nb_IA, num_IA, spriteTexture1, spriteTexture2, spriteTexture3, spriteTexture4, spriteTexture5, spriteTexture6, spriteTexture7, spriteTexture8);
                            routeEnCours=1;
                        }
                        else{
                            // milieu de route
                            delais = lanesSdlRouteSimple(renderer, i, j, spriteDecor,3, 2, pouletSurLane, poulet->tile, texture_piece,lane->coin,offsetX, spriteTexture, delais, orientationPoulet, coin,list_IA, nb_IA, num_IA, spriteTexture1, spriteTexture2, spriteTexture3, spriteTexture4, spriteTexture5, spriteTexture6, spriteTexture7, spriteTexture8);
                            routeEnCours=1 ;
                            //printf("%d\n",coin);
                        }
                    }
                    int u;
                    switch(lane->lenObstacle){
                        case(1):
                            if(j == poulet->y){
                                u = 1;
                            }
                            else{
                                u = 0;
                            }
                            if(lane->direction){
                                genereSdlVoiture(renderer, lane, texture_voiture1_av, i+80, j, offsetX, orientationPoulet, delais, spriteTexture, poulet->tile,u);
                            }
                            else{
                                genereSdlVoiture(renderer, lane, texture_voiture1_ar, i+80, j, offsetX, orientationPoulet, delais, spriteTexture, poulet->tile,u);
                            }
                            break;
                        case(2):
                        if(j == poulet->y){
                                u = 1;
                            }
                            else{
                                u = 0;
                            }
                            if(lane->direction){
                                genereSdlVoiture(renderer, lane, texture_voiture2_av, i+40, j, offsetX, orientationPoulet, delais, spriteTexture, poulet->tile,u);
                            }
                            else{
                                genereSdlVoiture(renderer, lane, texture_voiture2_ar, i+40, j, offsetX, orientationPoulet, delais, spriteTexture, poulet->tile,u);
                            }
                            break;
                        case(3):
                        if(j == poulet->y){
                                u = 1;
                            }
                            else{
                                u = 0;
                            }
                            if(lane->direction){
                                genereSdlVoiture(renderer, lane, texture_camion_av, i+10, j, offsetX, orientationPoulet, delais, spriteTexture, poulet->tile,u);
                            }
                            else{
                                genereSdlVoiture(renderer, lane, texture_camion_ar, i+10, j, offsetX, orientationPoulet, delais, spriteTexture, poulet->tile,u);
                            }
                            break;
                    }
                    break;
                case('b'):
                    if(pouletSurLane){
                        pouletSurRondin=true;
                    }
                    delais = lanesSdlRondins(renderer, i, j, r, spriteDecor, lane, pouletSurLane, poulet->tile, offsetX, spriteTexture, delais, orientationPoulet, texture_rondin1, texture_rondin2, texture_rondin3, list_IA, nb_IA, num_IA, spriteTexture1, spriteTexture2, spriteTexture3, spriteTexture4, spriteTexture5, spriteTexture6, spriteTexture7, spriteTexture8);
                    break;
                default:
                    break;
            }
            pouletSurLane = false;
        }


        SDL_PollEvent(&event);
        // Pour pouvoir quitter avec Echap
        if(event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE){
            leavePage = SDL_TRUE;
            quitter = 1;
        }
        if(event.type == SDL_KEYDOWN){//Touche pressée
            Mix_PlayChannel(-1, poulet_son, 0);
            Mix_VolumeChunk(poulet_son, 20);
            //if(*(coord_poulet+2) == 0){
            //    *(coord_poulet+2) = 1;
            //}
            switch (event.key.keysym.scancode){
                case SDL_SCANCODE_RIGHT:
                    // printf("Flèche droite pressée\n");
                    if(move_right(poulet)){
                        numTilePoulet ++;
                    }
                    orientationPoulet = 3;
                    //deplacement(renderer, 1, coord_poulet,spriteTexture, orientationPoulet, spriteTexture);
                    break;
                case SDL_SCANCODE_LEFT:
                    //printf("Flèche gauche pressée\n");
                    if(move_left(poulet)){
                        numTilePoulet --;
                    }
                    orientationPoulet = 2;
                    //deplacement(renderer, 2, coord_poulet,spriteTexture, orientationPoulet, spriteTexture);
                    break;
                case SDL_SCANCODE_UP: //ici à modifier pour aussi faire bouger le fond
                    //printf("Flèche haut pressée\n");
                    if(move_up(poulet, laneY(map, numLanePoulet-1))){
                        numLanePoulet --;
                        //deplacement(renderer, 3, coord_poulet,spriteTexture, orientationPoulet, spriteTexture);
                        i=i-50;
                        //*coord_poulet -= 20*2;
                        //*(coord_poulet+1) += 20;
                        if(enArrière == 0){
                            score ++;
                        }
                        else{
                            enArrière --;
                        }
                    }
                    orientationPoulet = 1;
                    break;
                case SDL_SCANCODE_DOWN:
                    //printf("Flèche bas pressée\n");
                    if(move_down(poulet, laneY(map, numLanePoulet+1))){
                        numLanePoulet ++;
                        enArrière ++ ;
                    }
                    orientationPoulet = 0;
                    //deplacement(renderer, 4, coord_poulet,spriteTexture, orientationPoulet, spriteTexture);
                    break;
                default:
                    break;
                }
        }
        // Temps d'apparition de l'image à l'écran
        i = i-1;
        delaisIA ++;
        // Met à jour la fenêtre
        SDL_RenderPresent(renderer);
        SDL_Delay(40);
        
        //timeB=clock_gettime();

        //time= (timeB - timeA)*constanteTime;
        // Met à jour les coordonnées des textures mouvantes des rondins, voitures
        updateMap(map, time);

        if(delaisIA>=5){
            update_IA(list_IA, num_IA, nb_IA, map);
            delaisIA = 0;
        }

        update_pos_Poulet(poulet, time);
        check_if_is_dead(poulet);
        if(!(poulet->alive)){
            SDL_RenderClear(renderer);
            SDL_Rect cuisse_rect_mort = genereRect(i, (17-poulet->y+3), 0, 15-poulet->tile);
            SDL_Rect spriteRectMort = {.x = 0*SPRITEWIDTH, .y = 8*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
            SDL_RenderCopy(renderer, spriteTexture, &spriteRectMort, &cuisse_rect_mort);
            SDL_RenderPresent(renderer);
            SDL_Delay(70);
            SDL_RenderClear(renderer);
            SDL_Rect cuisse_rect_mort2 = genereRect(i, (17-poulet->y+3), 0, 15-poulet->tile);
            SDL_Rect spriteRectMort2 = {.x = 1*SPRITEWIDTH, .y = 8*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
            SDL_RenderCopy(renderer, spriteTexture, &spriteRectMort2, &cuisse_rect_mort2);
            SDL_RenderPresent(renderer);
            SDL_Delay(70);
            SDL_RenderClear(renderer);
            SDL_Rect cuisse_rect_mort3 = genereRect(i, (17-poulet->y+3), 0, 15-poulet->tile);
            SDL_Rect spriteRectMort3 = {.x = 2*SPRITEWIDTH, .y = 8*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
            SDL_RenderCopy(renderer, spriteTexture, &spriteRectMort3, &cuisse_rect_mort3);
            SDL_RenderPresent(renderer);
            SDL_Delay(70);
            SDL_RenderClear(renderer);
            SDL_Rect cuisse_rect_mort4 = genereRect(i, (17-poulet->y+3), 0, 15-poulet->tile);
            SDL_Rect spriteRectMort4 = {.x = 3*SPRITEWIDTH, .y = 8*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
            SDL_RenderCopy(renderer, spriteTexture, &spriteRectMort4, &cuisse_rect_mort4);
            SDL_RenderPresent(renderer);
            SDL_Delay(70);
            //il faut arrêter le jeu et retourner au menu 
            leavePage=SDL_TRUE;
        }
    }
    // Une fois qu'on a appuyé sur Echap
Quit:
    printMap(map);
    removeTabVisu(tab);
    removeMap(map);
    for(int i=0;i<nb_IA;i++){
        destroyPoulet(list_IA[i]);
    }
    free(num_IA);
    if(map_son!=NULL){
        Mix_FreeChunk(map_son);
    }
    if(poulet_son!=NULL){
        Mix_FreeChunk(poulet_son);
    }
    free(choix);
    // destruction des textures
    removeTexture(texture_camion_ar);
    removeTexture(texture_camion_av);
    removeTexture(texture_rondin1);
    removeTexture(texture_rondin2);
    removeTexture(texture_rondin3);
    removeTexture(texture_voiture1_ar);
    removeTexture(texture_voiture1_av);
    removeTexture(texture_voiture2_ar);
    removeTexture(texture_voiture2_av);
    removeTexture(texture_wagon);
    removeTexture(texture_piece);
    removeTexture(spriteDecor);
    removeTexture(spriteTexture);

    destroyPoulet(poulet);
    *result = coin;
    *(result+1) = score;
    *(result+2) = quitter;
    return result;
}

