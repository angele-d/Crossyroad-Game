#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "lanes.h"
#include "jeuSDL.h"
#include "menuSDL.h"

void test(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture_herbe, SDL_Texture* texture_herbe_fleurie, SDL_Texture* texture_souche ,SDL_Texture* texture_arbre, SDL_Texture* texture_caillou){
    // Créer un rectangle pour mettre l'image du fond dedans
    for(int k=0; k<VIEWLENGTH; k++){
        SDL_Rect rect = {4000+i-j*270-k*120,-800+500-i+k*50,300,450};
        int m = randomNb(2);
        if(m==0){
            m=randomNb(2);
            if(m==0){
                SDL_RenderCopy(renderer, texture_herbe, NULL, &rect);
            }
            else{
                SDL_RenderCopy(renderer, texture_herbe_fleurie, NULL, &rect);
            }
        }
        else{
            m=randomNb(3);
            if(m==0){
                SDL_RenderCopy(renderer, texture_arbre, NULL, &rect);
            }
            else{
                if (m==1){
                    SDL_RenderCopy(renderer, texture_souche, NULL, &rect);
                }
                else{
                    SDL_RenderCopy(renderer, texture_caillou, NULL, &rect);
                }
            }
        }
    }
}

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

int* deplacement(SDL_Renderer *renderer, int sens, int* coord,SDL_Texture *cuisse){
    //longueur du saut du poulet
    int bond = 36;
    coord = sens_dep(sens,bond, coord);
    SDL_Rect cuisse_rect = {*coord,*(coord+1),360,540};
    switch(*(coord+2)){
        //case en fonction du stade du saut où on est ?
        case 1:
        case 2:
        case 3:
        case 4:
            SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);
            *(coord+2) += 1;
            break;
        case 5:
            SDL_RenderCopy(renderer, cuisse, NULL, &cuisse_rect);
            *(coord+2) = 0;
            break;
        default:
            break;
    }
    return coord;
}

int mainGame(SDL_Window* window, SDL_Renderer* renderer, int* choix){
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        fprintf(stderr, "Erreur SDL_mixer : %s\n", Mix_GetError());
        exit(1);
    }
    srand(time(NULL));
    
    int statut = EXIT_SUCCESS;
    // Créer ce qui va nous permettre de dessiner et d'agir sur la fenêtre
    Mix_Chunk *map_son = NULL;
    switch(*choix){
        case 1:
            map_son = Mix_LoadWAV("Musique/map1.wav");
            break;
        case 2:
            map_son = Mix_LoadWAV("Musique/map2.wav");
            break;
        case 3:
            map_son = Mix_LoadWAV("Musique/map3.wav");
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


    SDL_Rect cuisse_rect = {-200,-200,300,300};
    SDL_Event event;
    SDL_bool leavePage = SDL_FALSE;
    int i=300;
    // Coordonnées du poulet initiales
    int coord_poulet[] = {300, -100, 0};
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
    int numLanePoulet;
    int numTilePoulet;
    bool pouletSurLane = false;

    //pour gestion sprite sheet
    int spriteWidth = 30;
    int spriteHeight = 45;
    int offsetX = 0;
    int time = 100; // ???? à trouver par tatonnement
    int offsetY =0;
    int delais = 0;
    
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
                    laneSdlHerbe(renderer, i, j, texture_herbe_fleurie, texture_herbe, texture_caillou, texture_arbre, texture_souche, tabVisuInt, pouletSurLane, numTilePoulet);
                    break;
                case('t'):
                    laneSdlTrain(renderer, i, j, texture_rail, pouletSurLane, numTilePoulet);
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
                    laneSdlRiviereLylipad(renderer ,i , j, texture_eau, texture_nenuphar,lane, pouletSurLane, numTilePoulet);
                    break;
                case('r'): 
                    laneSuivante = laneY(map, j-1);
                    if(laneSuivante->type != 'r'){
                        if(routeEnCours==0){
                            // Aucune route n'est encore commencé, donc on est sur une route unique
                            lanesSdlRouteSimple(renderer, i, j, texture_route_unique, lane, pouletSurLane, numTilePoulet);
                            routeEnCours=0;
                        }
                        else{
                            // fin de route
                            lanesSdlRouteSimple(renderer, i, j, texture_route_fin, lane, pouletSurLane, numTilePoulet);
                            routeEnCours=0; // on indique qu'on arrête la route
                        }
                    }
                    else{
                        if(routeEnCours==0){
                            // début de route
                            lanesSdlRouteSimple(renderer, i, j, texture_route_deb1, lane, pouletSurLane, numTilePoulet);
                            routeEnCours=1;
                        }
                        else{
                            // milieu de route
                            lanesSdlRouteSimple(renderer, i, j, texture_route_milieu1, lane, pouletSurLane, numTilePoulet);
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
                    lanesSdlRondins(renderer, i, j, texture_eau, lane, pouletSurLane, numTilePoulet);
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
                    deplacement(renderer, 1, coord_poulet,spriteTexture);
                    break;
                case SDL_SCANCODE_LEFT:
                    //printf("Flèche gauche pressée\n");
                    numTilePoulet --;
                    deplacement(renderer, 2, coord_poulet,spriteTexture);
                    break;
                case SDL_SCANCODE_UP: //ici à modifier pour aussi faire bouger le fond
                    //printf("Flèche haut pressée\n");
                    numLanePoulet ++;
                    deplacement(renderer, 3, coord_poulet,spriteTexture);
                    i=i-23;
                    *coord_poulet -= 20*2;
                    *(coord_poulet+1) += 20;
                    break;
                case SDL_SCANCODE_DOWN:
                    //printf("Flèche bas pressée\n");
                    numLanePoulet --;
                    deplacement(renderer, 4, coord_poulet,spriteTexture);
                    break;
                default:
                    if(delais==1){ 
                        offsetX ++;
                        offsetX = offsetX % 4;
                        delais=0;
                    }
                    else{
                        delais =1;
                    }
                    break;
                }
        
        SDL_Rect spriteRect = {.x = offsetX*spriteWidth, .y = offsetY*spriteHeight, .w = spriteWidth, .h = spriteHeight};
        SDL_Rect cuisse_rect = {*coord_poulet,*(coord_poulet+1),360,540};
        SDL_RenderCopy(renderer, spriteTexture, &spriteRect, &cuisse_rect);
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

    removeTexture(texture);
    removeTexture(cuisse);
    
    if(NULL != renderer)
        SDL_DestroyRenderer(renderer);
    if(NULL != window)
        SDL_DestroyWindow(window);
    SDL_Quit();
    return statut;
}


int main(void){
    // Initialise la fenêtre
    SDL_Renderer *renderer = NULL;
    int statut = EXIT_FAILURE;

    if(0 < SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        goto Quit;
    }
    SDL_Window* window = SDL_CreateWindow("Jeu de le poulet", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_SHOWN);
    if(NULL == window)
    {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s", SDL_GetError());
        goto Quit;
    }
    renderer = SDL_CreateRenderer(window, -1,SDL_RENDERER_PRESENTVSYNC);
    if(NULL == renderer)
    {
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s", SDL_GetError());
        statut = EXIT_FAILURE;
        goto Quit;
    }
    if (Mix_Init(MIX_INIT_MP3 | MIX_INIT_OGG) == 0) {
        printf("Erreur Mix_Init : %s\n", Mix_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        fprintf(stderr, "Erreur SDL_mixer : %s\n", Mix_GetError());
        exit(1);
    }
     
    statut = EXIT_SUCCESS;

    //Lancement du menu
    
    int* choix = menuSDL(window, renderer);
    
    printf("Menu closed \n");


    //Lancement du jeu !
    if (mainGame(window, renderer,choix) == EXIT_FAILURE){
        fprintf(stderr,"Erreur dans mainGame : %s", SDL_GetError());
        goto Quit;
    }

Quit:
    if(NULL != renderer)
        SDL_DestroyRenderer(renderer);
    if(NULL != window)
        SDL_DestroyWindow(window);
    SDL_Quit();
    return statut;
}
