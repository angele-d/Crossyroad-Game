#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "lanes.h"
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

int* mainGame(SDL_Window* window, SDL_Renderer* renderer, int* choix, int* result){
    char* biome = "prairie";
    int coin = 0;
    int quitter = 0;
    int score = 0;
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        fprintf(stderr, "Erreur SDL_mixer : %s\n", Mix_GetError());
        exit(1);
    }
    srand(time(NULL));
    // Créer ce qui va nous permettre de dessiner et d'agir sur la fenêtre
    Mix_Chunk *map_son = NULL;
    switch(*choix){
        case 1:
            map_son = Mix_LoadWAV("Musique/map1.wav");
            biome = "prairie";
            break;
        case 2:
            map_son = Mix_LoadWAV("Musique/map2.wav");
            biome = "rose";
            break;
        case 3:
            map_son = Mix_LoadWAV("Musique/map3.wav");
            biome = "desert";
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

    SDL_Texture* texture = IMG_LoadTexture(renderer, "tiles.png");
    SDL_Texture* cuisse = IMG_LoadTexture(renderer, "sprites/cuisse.png");

    // Importation des textures 
    // SDL_Texture* texture_herbe = IMG_LoadTexture(renderer, "sprites/"+biome+"/herbe.png");

    //Recupération de la sprite sheet du poulet

    SDL_Surface *spriteSurface = IMG_Load("sprites/poulet/poulet_spritesheet.png");
    if (!spriteSurface) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite surface init: %s", IMG_GetError());
        exit(-1);
    }

    SDL_Texture *spriteTexture = SDL_CreateTextureFromSurface(renderer, spriteSurface);
    if (!spriteTexture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite texture init: %s", SDL_GetError());
        exit(-1);
    }

    SDL_FreeSurface(spriteSurface);

    // importation des autres texture (à mettre en sprite sheet après ?)

    SDL_Texture* texture_herbe = IMG_LoadTexture(renderer, "sprites/biome prairie/herbe.png");
    SDL_Texture* texture_herbe_fleurie = IMG_LoadTexture(renderer, "sprites/biome prairie/herbe_fleurs.png");
    SDL_Texture* texture_arbre = IMG_LoadTexture(renderer, "sprites/biome prairie/arbre.png");
    SDL_Texture* texture_caillou = IMG_LoadTexture(renderer, "sprites/caillou.png");
    SDL_Texture* texture_souche = IMG_LoadTexture(renderer, "sprites/souche_arbre.png");
    SDL_Texture* texture_eau = IMG_LoadTexture(renderer, "sprites/biome prairie/eau.png");
    SDL_Texture* texture_nenuphar = IMG_LoadTexture(renderer, "sprites/biome prairie/nenuphar.png");
    SDL_Texture* texture_route_deb1 = IMG_LoadTexture(renderer, "sprites/route_debut_1.png");
    SDL_Texture* texture_route_unique = IMG_LoadTexture(renderer, "sprites/route_unique.png");
    SDL_Texture* texture_route_milieu1 = IMG_LoadTexture(renderer, "sprites/route_milieu_1.png");
    SDL_Texture* texture_route_fin = IMG_LoadTexture(renderer, "sprites/route_fin.png");
    SDL_Texture* texture_rail = IMG_LoadTexture(renderer, "sprites/rail.png");
    SDL_Texture* texture_rondin1 = IMG_LoadTexture(renderer, "sprites/rondins.png");
    SDL_Texture* texture_rondin2 = IMG_LoadTexture(renderer, "sprites/rondins2.png");
    SDL_Texture* texture_rondin3 = IMG_LoadTexture(renderer, "sprites/rondins3.png");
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
    int i=300;
    // Coordonnées du poulet initiales
    int coord_poulet[] = {350, 300, 0};
    SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);

    Map* map = startMap(17);
    TabVisu* tab = createVisu();
    tab = genereTabVisuMap(map, tab);
    int routeEnCours = 0;
    //Map* mapIntermediaire = mapCopy(map); 
    Lane* lane;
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
    int time = 100; // ???? à trouver par tatonnement
    int offsetY =0;
    int delais = 0;
    int orientationPoulet = 0; // 0 = vers l'arrière, 1 = vers l'avant, 2 = vers la gauche, 3 = vers la droite (en fonction de la spritesheet)
    
    while(!leavePage){
        // Nettoie la page avant de faire apparaître le reste
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if(i<=228){
            // on re-génère la map en faisant bouger toutes les lanes d'un cran, et en en ajoutant une
            nextLaneType = laneProba(map,0);
            removeLaneFromMap(map);
            switch (nextLaneType){
                case 'p':
                    map = addLaneToMap(map,generePrairie(map,0));
                    break;
                case 'r':
                    map = addLaneToMap(map,genereRoute(map,0));
                    break;
                case 'l':
                    map = addLaneToMap(map,genereRivièreLylipad(map,0));
                    break;
                case 'b':
                    map = addLaneToMap(map,genereRondins(map,0));
                    break;
                case 't':
                    map = addLaneToMap(map,genereTrain());
                    map -> lane -> timer = 15000;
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
                    laneSdlHerbe(renderer, i, j, texture_herbe_fleurie, texture_herbe, texture_caillou, texture_arbre, texture_souche, tabVisuInt, pouletSurLane, numTilePoulet,texture_piece, lane->coin, offsetX, offsetY, spriteTexture, delais, orientationPoulet);
                    break;
                case('t'):
                    laneSdlTrain(renderer, i, j, texture_rail, pouletSurLane, numTilePoulet, texture_piece, lane->coin, offsetX, offsetY, spriteTexture, delais, orientationPoulet);
                    if(trainEnCours){
                        genereSdlTrain(renderer, lane, texture_wagon, i, j, coordTrain);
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
                            genereSdlTrain(renderer, lane, texture_wagon, i, j, coordTrain);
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
                    laneSdlRiviereLylipad(renderer ,i , j, texture_eau, texture_nenuphar,lane, pouletSurLane, numTilePoulet, texture_piece, lane->coin, offsetX, offsetY, spriteTexture, delais, orientationPoulet);
                    break;
                case('r'): 
                    laneSuivante = laneY(map, j-1);
                    if(laneSuivante->type != 'r'){
                        if(routeEnCours==0){
                            // Aucune route n'est encore commencé, donc on est sur une route unique
                            lanesSdlRouteSimple(renderer, i, j, texture_route_unique, lane, pouletSurLane, numTilePoulet, texture_piece, lane->coin, offsetX, offsetY, spriteTexture, delais, orientationPoulet);
                            routeEnCours=0;
                        }
                        else{
                            // fin de route
                            lanesSdlRouteSimple(renderer, i, j, texture_route_fin, lane, pouletSurLane, numTilePoulet, texture_piece, lane->coin, offsetX, offsetY, spriteTexture, delais, orientationPoulet);
                            routeEnCours=0; // on indique qu'on arrête la route
                        }
                    }
                    else{
                        if(routeEnCours==0){
                            // début de route
                            lanesSdlRouteSimple(renderer, i, j, texture_route_deb1, lane, pouletSurLane, numTilePoulet, texture_piece, lane->coin, offsetX, offsetY, spriteTexture, delais, orientationPoulet);
                            routeEnCours=1;
                        }
                        else{
                            // milieu de route
                            lanesSdlRouteSimple(renderer, i, j, texture_route_milieu1, lane, pouletSurLane, numTilePoulet, texture_piece,lane->coin,offsetX, offsetY, spriteTexture, delais, orientationPoulet);
                            routeEnCours=1 ;
                        }
                    }
                    switch(lane->lenObstacle){
                        case(1):
                            if(lane->direction){
                                genereSdlVoiture(renderer, lane, texture_voiture1_av, i, j);
                            }
                            else{
                                genereSdlVoiture(renderer, lane, texture_voiture1_ar, i, j);
                            }
                            break;
                        case(2):
                            if(lane->direction){
                                genereSdlVoiture(renderer, lane, texture_voiture2_av, i, j);
                            }
                            else{
                                genereSdlVoiture(renderer, lane, texture_voiture2_ar, i, j);
                            }
                            break;
                        case(3):
                            if(lane->direction){
                                genereSdlVoiture(renderer, lane, texture_camion_av, i, j);
                            }
                            else{
                                genereSdlVoiture(renderer, lane, texture_camion_ar, i, j);
                            }
                            break;
                    }
                    break;
                case('b'):
                    lanesSdlRondins(renderer, i, j, texture_eau, lane, pouletSurLane, numTilePoulet, texture_piece, lane->coin, offsetX, offsetY, spriteTexture, delais, orientationPoulet);
                    switch(lane->lenObstacle){
                        case(1):
                            genereSdlRondin(renderer, lane, texture_rondin1, i, j);
                            break;
                        case(2):
                            genereSdlRondin(renderer, lane, texture_rondin2, i, j);
                            break;
                        case(3):
                            genereSdlRondin(renderer, lane, texture_rondin3, i, j);
                            break;
                    }                    
                    break;
                default:
                    break;
            }
            pouletSurLane = false;
        }

        // Met à jour les coordonnées des textures mouvantes des rondins, voitures
        updateMap(map, time);

        // Fait bouger le poulet avec le fond
        *coord_poulet -= 2;
        *(coord_poulet+1) += 1;

        SDL_PollEvent(&event);
        // Pour pouvoir quitter avec Echap
        if(event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
            leavePage = SDL_TRUE;
            quitter = 1;
        if(event.type == SDL_KEYDOWN)//Touche pressée
            Mix_PlayChannel(-1, poulet_son, 0);
            Mix_VolumeChunk(poulet_son, 20);
            if(*(coord_poulet+2) == 0){
                *(coord_poulet+2) = 1;
            }
            switch (event.key.keysym.scancode){
                case SDL_SCANCODE_RIGHT:
                    // printf("Flèche droite pressée\n");
                    numTilePoulet ++;
                    orientationPoulet = 3;
                    //deplacement(renderer, 1, coord_poulet,spriteTexture, orientationPoulet, spriteTexture);
                    break;
                case SDL_SCANCODE_LEFT:
                    //printf("Flèche gauche pressée\n");
                    numTilePoulet --;
                    orientationPoulet = 2;
                    //deplacement(renderer, 2, coord_poulet,spriteTexture, orientationPoulet, spriteTexture);
                    break;
                case SDL_SCANCODE_UP: //ici à modifier pour aussi faire bouger le fond
                    //printf("Flèche haut pressée\n");
                    numLanePoulet --;
                    orientationPoulet = 1;
                    //deplacement(renderer, 3, coord_poulet,spriteTexture, orientationPoulet, spriteTexture);
                    i=i-23;
                    *coord_poulet -= 20*2;
                    *(coord_poulet+1) += 20;
                    break;
                case SDL_SCANCODE_DOWN:
                    //printf("Flèche bas pressée\n");
                    numLanePoulet ++;
                    orientationPoulet = 0;
                    //deplacement(renderer, 4, coord_poulet,spriteTexture, orientationPoulet, spriteTexture);
                    break;
                default:
                offsetY=orientationPoulet;
                    if(delais==1){ 
                        if(orientationPoulet==0 || orientationPoulet==3){
                            offsetX ++;
                            offsetX = offsetX % 4;
                            delais=0;
                        }
                        else{
                            offsetX ++;
                            offsetX = offsetX % 3;
                            delais =0;
                        }
                    }
                    else{
                        delais =1;
                    }
                    break;
                }
        
        //SDL_Rect spriteRect = {.x = offsetX*SPRITEWIDTH, .y = offsetY*SPRITEHEIGHT, .w = SPRITEWIDTH, .h = SPRITEHEIGHT};
        //SDL_Rect cuisse_rect = {*coord_poulet,*(coord_poulet+1),360,540};
        //SDL_RenderCopy(renderer, spriteTexture, &spriteRect, &cuisse_rect);
        // Temps d'apparition de l'image à l'écran
        SDL_Delay(40);
        i = i-1;
        // Met à jour la fenêtre
        SDL_RenderPresent(renderer);
    }
    // Une fois qu'on a appuyé sur Echap
Quit:
    removeTabVisu(tab);
    removeMap(map);
    if(map_son!=NULL){
        Mix_FreeChunk(map_son);
    }
    if(poulet_son!=NULL){
        Mix_FreeChunk(poulet_son);
    }
    free(choix);
    // destruction des textures
    removeTexture(texture_arbre);
    removeTexture(texture_caillou);
    removeTexture(texture_camion_ar);
    removeTexture(texture_camion_av);
    removeTexture(texture_eau);
    removeTexture(texture_herbe);
    removeTexture(texture_herbe_fleurie);
    removeTexture(texture_nenuphar);
    removeTexture(texture_rail);
    removeTexture(texture_rondin1);
    removeTexture(texture_rondin2);
    removeTexture(texture_rondin3);
    removeTexture(texture_route_deb1);
    removeTexture(texture_route_fin);
    removeTexture(texture_route_milieu1);
    removeTexture(texture_route_unique);
    removeTexture(texture_souche);
    removeTexture(texture_voiture1_ar);
    removeTexture(texture_voiture1_av);
    removeTexture(texture_voiture2_ar);
    removeTexture(texture_voiture2_av);
    removeTexture(texture_wagon);
    removeTexture(texture_piece);

    removeTexture(texture);
    removeTexture(cuisse);
    
    if(NULL != renderer)
        SDL_DestroyRenderer(renderer);
    if(NULL != window)
        SDL_DestroyWindow(window);
    *result = coin;
    *(result+1) = score;
    *(result+2) = quitter;
    return result;
}

