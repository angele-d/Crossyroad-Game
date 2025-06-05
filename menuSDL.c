#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "menuSDL.h"
#include "option.h"
#include "jeu.h"

int purchasedIA[8] = {0,0,0,0,0,0,0,0};
int nbRects = 0;


int checkRectAtPos(SDL_Point click, RectInfo allRects[], int nbRects){
    /* Verifie quel "bouton" du menu a été pressé par la souris
    Jouer: 0
    Acheter poulet 1: 1
    Acheter poulet 2: 2
     etc...
    Aucun de ceux là: -1
    */
   for(int i = 0; i < nbRects; i++){
    if(SDL_PointInRect(&click, &allRects[i].rect))
        return i;
   }
   return -1;
}

void libereNum(SDL_Texture* num[]){
    for(int i=0;i<10;i++){
        if(num[i]!=NULL){
            SDL_DestroyTexture(num[i]);
        }
    }
}

RectInfo* addRect(SDL_Rect rect, SDL_Rect sprite, SDL_Texture* texture, RectInfo allRects[]){
    allRects[nbRects].rect = rect;
    allRects[nbRects].sprite = sprite;
    allRects[nbRects].texture = texture;
    nbRects++;
    return allRects;
}

void remplaceRect(SDL_Rect rect, SDL_Rect sprite, SDL_Texture* texture, int nbRects, RectInfo allRects[]){
    if(nbRects >= LENALLRECTS) return;
    allRects[nbRects].rect = rect;
    allRects[nbRects].sprite = sprite;
    allRects[nbRects].texture = texture;
}

void drawRects(SDL_Renderer* renderer, RectInfo* allRects, int nbRects){
    for(int i = 0; i < nbRects; i++){
        if(i<2 || i>9 || nbRects<=4){
            SDL_RenderCopy(renderer, allRects[i].texture, NULL, &allRects[i].rect);
        }
        else{
            SDL_RenderCopy(renderer, allRects[i].texture, &allRects[i].sprite, &allRects[i].rect);
        }
    }
}

void libereAllRects(RectInfo* allRects, int nbRects){
    for(int i = 0 ; i < nbRects; i++){
        if(NULL != allRects[i].texture)
        SDL_DestroyTexture(allRects[i].texture);
    }
}

void drawPurshasedIA(SDL_Renderer* renderer, int rendererHeight, RectInfo allRects[]){
    int nbPurshasedIA = 0;
    for(int i = 0; i < 8; i++){
        for(int j = 1 ; j <= purchasedIA[i] ; j++){
            SDL_Rect rect = {110*(nbPurshasedIA%17),2*rendererHeight/3+110*(nbPurshasedIA/17)-60,120,180};
            SDL_RenderCopy(renderer, allRects[i+2].texture, &allRects[i+2].sprite,&rect);
            nbPurshasedIA += 1;
        }
    }
}

void makeIATextures(int rendererWidth, int rendererHeight, int offsetX, int spriteWidth,int offsetY,int spriteHeight, SDL_Texture* IA_tab[],RectInfo allRects[],int nbRects){
    for(int i = 0; i < 8; i++){ //8 poulets IA differents
        SDL_Rect spriteRect = {.x = offsetX*spriteWidth, .y = offsetY*spriteHeight, .w = spriteWidth, .h = spriteHeight};
        SDL_Rect rectIA = {(rendererWidth)/9+180*i,(rendererHeight)/3-30,120,180};
        if(nbRects<10){
            allRects = addRect(rectIA,spriteRect,IA_tab[i], allRects);
        }
        else{
            remplaceRect(rectIA,spriteRect,IA_tab[i], i+2, allRects);
        }
    }
}

void makeIADestroyTextures(SDL_Renderer* renderer, int rendererWidth, int rendererHeight,RectInfo allRects[]){
    SDL_Texture* IADestroyer = IMG_LoadTexture(renderer,"templatesMenu/moins.png");;
    for(int i = 0; i < 8; i++){ //8 destroyers de poulet IA differents
        SDL_Rect rectIA = {(rendererWidth)/9+180*i+10,(rendererHeight)/3+150,100,60};
        allRects = addRect(rectIA,rectIA,IADestroyer, allRects);
    }
}

void prix_poulet(int rendererWidth, int rendererHeight, SDL_Texture* num[],RectInfo allRects[]){
    int reste = 0;
    int coin = 0;
    int j;
    SDL_Rect rect = {(rendererWidth)/9+10,(rendererHeight)/3+200,100,60};
    allRects = addRect(rect,rect,num[5], allRects);
    for(int i = 1; i < 8; i++){
        coin = (i+1)*5;
        j = 0;
        while(coin > 0){
            reste = coin % 10;
            coin = coin / 10;
            SDL_Rect rect = {(rendererWidth)/9+180*i+40-j*50,(rendererHeight)/3+200,100,60};
            allRects = addRect(rect,rect,num[reste], allRects);
            j++;
        }
    }
}

void affiche_coin(int coin,SDL_Texture* num[],int rendererWidth,RectInfo coin_tab[]){
    int reste = 0;
    int i = 0;
    int passage = 4;
    while(passage > 0){
        reste = coin % 10;
        coin = coin / 10;
        SDL_Rect rect = {(rendererWidth-200)-i*60,20,100,100};
        coin_tab[4-passage].rect = rect;
        coin_tab[4-passage].sprite = rect;
        coin_tab[4-passage].texture = num[reste];
        i++;
        passage--;
    }
}

int gestion_coin(int coin, int action, int prix){
    switch(action){
        //1 = achat poulet
        case 1:
            if(prix > coin){
                return coin;
            }
            return coin-prix;
        //2 = remboursement poulet
        case 2:
            return coin+prix;
        default:
            fprintf(stderr, "gestion_coin: action mal paramétrée\n");
            return coin;
    }
}

void affiche_HighestScore(int highestScore, SDL_Texture* num[], RectInfo highestScore_tab[]){
    int reste = 0;
    int i = 1;
    int passage = 4;
    while(passage > 0){
        reste = highestScore % 10;
        highestScore = highestScore / 10;
        SDL_Rect rect = {330-i*60,20,100,100};
        highestScore_tab[4-passage].rect = rect;
        highestScore_tab[4-passage].sprite = rect;
        highestScore_tab[4-passage].texture = num[reste];
        i++;
        passage--;
    }
}

void modifFichierScores(int score, int coin){
    FILE* fichier = fopen("scoresAllTime.txt","r");
    if(fichier == NULL){
        fprintf(stderr,"Erreur ouverture du fichier\n");
        return;
    }
    int oldScore; int oldNbCoin;
    fscanf(fichier, "Highest score: %d\nCoins: %d",&oldScore, &oldNbCoin);
    fclose(fichier);
    fichier = fopen("scoresAllTime.txt","w");
    int highestScore = oldScore;
    if(oldScore < score){highestScore = score;} 
    fprintf(fichier, "Highest score: %d\nCoins: %d", highestScore, coin);
    fclose(fichier);
}

int* menuSDL(SDL_Renderer* renderer,Mix_Chunk* play){
    nbRects = 0;
    RectInfo* allRects = malloc(sizeof(RectInfo)*LENALLRECTS);
    RectInfo* coin_tab = malloc(sizeof(RectInfo)*4);
    RectInfo* highestScore_tab = malloc(sizeof(RectInfo)*4);
    SDL_Texture* num[10];
    SDL_Texture* IA_text[8];
    //Au cas où il y a des "Goto Quit" (pour pas faire bug)
    int* choix = malloc(sizeof(int)*3);
    *choix = -1;
    *(choix+1) = -1;
    *(choix+2) = 0;

    num[0] = IMG_LoadTexture(renderer,"sprites/Numéro/0.png");
    num[1] = IMG_LoadTexture(renderer,"sprites/Numéro/1.png");
    num[2] = IMG_LoadTexture(renderer,"sprites/Numéro/2.png");
    num[3] = IMG_LoadTexture(renderer,"sprites/Numéro/3.png");
    num[4] = IMG_LoadTexture(renderer,"sprites/Numéro/4.png");
    num[5] = IMG_LoadTexture(renderer,"sprites/Numéro/5.png");
    num[6] = IMG_LoadTexture(renderer,"sprites/Numéro/6.png");
    num[7] = IMG_LoadTexture(renderer,"sprites/Numéro/7.png");
    num[8] = IMG_LoadTexture(renderer,"sprites/Numéro/8.png");
    num[9] = IMG_LoadTexture(renderer,"sprites/Numéro/9.png");

    IA_text[0] = IMG_LoadTexture(renderer,"sprites/poulet/poulet_spritesheet_IA1.png");
    IA_text[1] = IMG_LoadTexture(renderer,"sprites/poulet/poulet_spritesheet_IA2.png");
    IA_text[2] = IMG_LoadTexture(renderer,"sprites/poulet/poulet_spritesheet_IA3.png");
    IA_text[3] = IMG_LoadTexture(renderer,"sprites/poulet/poulet_spritesheet_IA4.png");
    IA_text[4] = IMG_LoadTexture(renderer,"sprites/poulet/poulet_spritesheet_IA5.png");
    IA_text[5] = IMG_LoadTexture(renderer,"sprites/poulet/poulet_spritesheet_IA6.png");
    IA_text[6] = IMG_LoadTexture(renderer,"sprites/poulet/poulet_spritesheet_IA7.png");
    IA_text[7] = IMG_LoadTexture(renderer,"sprites/poulet/poulet_spritesheet_IA8.png");


    SDL_Texture* fondMenu = NULL;
    SDL_Texture* buttonPlay = NULL;
    SDL_Texture* buttonOption = NULL;
    SDL_Texture* textureTitre = NULL;
    int spriteWidth = 30;
    int spriteHeight = 45;
    int offsetX = 0;
    int offsetY = 0;

    Mix_Chunk *musique = Mix_LoadWAV("Musique/Detente.wav");
    Mix_Chunk *bip = Mix_LoadWAV("Musique/bip.wav");
    
    if (!musique || !bip || !play) {
        printf("Erreur chargement son : %s\n", Mix_GetError());
        goto Quit;
    }
    // Boucle infinie
    Mix_PlayChannel(-1, musique, -1);
    // Mix_HaltChannel(canal);

    fondMenu = IMG_LoadTexture(renderer, "templatesMenu/fondMenuTEMP.png");
    if(NULL == fondMenu)
    {
        fprintf(stderr, "Erreur IMG_LoadTexture : %s", SDL_GetError());
        goto Quit;
    }
    SDL_SetTextureBlendMode(fondMenu, SDL_BLENDMODE_BLEND);

    //Creaction rectangles des differents bouttons
    int rendererWidth, rendererHeight; //Taille du renderer
    SDL_GetRendererOutputSize(renderer, &rendererWidth, &rendererHeight);

    buttonPlay = IMG_LoadTexture(renderer,"templatesMenu/bouttonStart.png");
    buttonOption = IMG_LoadTexture(renderer, "templatesMenu/option.png");
    if(NULL == buttonPlay){
        fprintf(stderr, "Erreur IMG_LoadTexture : %s", SDL_GetError());
        goto Quit;
    }
    if(NULL == buttonOption){
        fprintf(stderr, "Erreur IMG_LoadTexture : %s", SDL_GetError());
        goto Quit;
    }
    //Titre
    SDL_Rect rectTitre = {rendererWidth/4,0,rendererWidth/2,150};
    textureTitre = IMG_LoadTexture(renderer, "templatesMenu/titre.png");
    if(NULL == textureTitre){
        fprintf(stderr, "Erreur IMG_LoadTexture : %s", SDL_GetError());
        goto Quit;
    }
    //Bouton Play
    SDL_Rect rectPlay = {(rendererWidth)/3+100,rendererHeight*1/4,450,120};
    allRects = addRect(rectPlay,rectPlay,buttonPlay, allRects);
    //Bouton Option
    SDL_Rect rectOption = {rendererWidth/3+100,rendererHeight*7/8,450,120};
    allRects = addRect(rectOption,rectOption,buttonOption, allRects);

    //Achat de pouletos
    makeIATextures(rendererWidth,rendererHeight, offsetX, spriteWidth, offsetY, spriteHeight,IA_text,allRects, nbRects);
    makeIADestroyTextures(renderer,rendererWidth,rendererHeight,allRects);
    prix_poulet(rendererWidth, rendererHeight,num, allRects);
    //Icone nb Coin
    SDL_Texture* coin_piece = IMG_LoadTexture(renderer,"sprites/piece.png");
    SDL_Rect rect_coin = {rendererWidth-190,-300,280,450};
    allRects = addRect(rect_coin,rect_coin,coin_piece, allRects);
    //Trophee Highest Score
    SDL_Texture* trophee = IMG_LoadTexture(renderer,"templatesMenu/tropheeTEMP.png");
    if(trophee == NULL){fprintf(stderr,"Problème image du trophee\n"); return NULL;}
    SDL_Rect rect_trophee = {0,20,100,100};
    allRects = addRect(rect_trophee,rect_trophee,trophee, allRects);

    //Recup les données de scoresAllTime.txt
    FILE* scoresAllTime = fopen("scoresAllTime.txt","r");
    if(scoresAllTime == NULL){fprintf(stderr,"Pb fichier scores\n"); return NULL;}
    int coin; int highestScore;
    fscanf(scoresAllTime, "Highest score: %d\nCoins: %d",&highestScore, &coin);
    fclose(scoresAllTime);
    affiche_coin(coin,num,rendererWidth,coin_tab);
    affiche_HighestScore(highestScore, num, highestScore_tab);

    //Events

    SDL_Event event;
    SDL_bool leavePage = SDL_FALSE;
    int bruit_poulet = 1;
    int bruit_map = 1;

    while(!leavePage){
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 211, 211, 211, 255);
        SDL_RenderCopy(renderer,fondMenu,NULL,NULL);
        SDL_RenderCopy(renderer, textureTitre, NULL, &rectTitre);
        drawRects(renderer, allRects, nbRects);
        drawRects(renderer, coin_tab, 4);
        drawRects(renderer, highestScore_tab, 4);
        drawPurshasedIA(renderer,rendererHeight,allRects);

        SDL_FlushEvent(SDL_MOUSEMOTION);
        SDL_PollEvent(&event);
        // Pour pouvoir quitter avec Echap
        if(event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE){
            leavePage = SDL_TRUE;
            *(choix+2) = 1;
        }
        if(event.type == SDL_MOUSEBUTTONDOWN){//Bouton de la souris pressee
            if(event.button.button == SDL_BUTTON_LEFT && event.button.state == SDL_PRESSED){
                SDL_Point click = {event.button.x,event.button.y};
                int buttonPressed = checkRectAtPos(click, allRects, nbRects);
                switch (buttonPressed){
                    case 0: //Play
                        Mix_PlayChannel(-1, play, 0);
                        leavePage = SDL_TRUE;
                        break;
                    case 1: //Option
                        Mix_PlayChannel(-1, play, 0);
                        Mix_VolumeChunk(musique, 20);
                        int* optionChoice = option(renderer,fondMenu,event, bruit_poulet, bruit_map);
                        bruit_map = optionChoice[1];
                        bruit_poulet = optionChoice[0];
                        free(optionChoice);
                        Mix_VolumeChunk(musique, 128);
                        SDL_RenderClear(renderer);
                        SDL_SetRenderDrawColor(renderer, 211, 211, 211, 255);
                        SDL_RenderCopy(renderer,fondMenu,NULL,NULL);
                        drawRects(renderer, allRects, nbRects);
                        drawRects(renderer, coin_tab, 4);
                        drawRects(renderer, highestScore_tab, 4);
                        drawPurshasedIA(renderer,rendererHeight,allRects);
                        
                        break;
                    default:
                        if(2 <= buttonPressed && buttonPressed <= 9){ //Add poulet
                            Mix_PlayChannel(-1, bip, 0);
                            int n = gestion_coin(coin,1,5*(buttonPressed-1));
                            if(n != coin){
                                purchasedIA[buttonPressed-2] += 1;
                                coin = n;
                                affiche_coin(coin, num, rendererWidth, coin_tab);
                                drawRects(renderer, coin_tab, 4);
                            }
                        }
                        if(10 <= buttonPressed && buttonPressed <= 17){ //Remove poulet
                            Mix_PlayChannel(-1, bip, 0);
                            if(purchasedIA[buttonPressed-8-2]>0){
                                coin = gestion_coin(coin,2,5*(buttonPressed-9));
                                purchasedIA[buttonPressed-8-2] -= 1;
                                affiche_coin(coin, num, rendererWidth, coin_tab);
                                drawRects(renderer, coin_tab, 4);
                            }
                        }
                        break;
                }
            }
        }
        if(offsetX==3){
            offsetX = 0;
        }
        else{
            offsetX += 1;
        }
        makeIATextures(rendererWidth, rendererHeight, offsetX, spriteWidth,offsetY,spriteHeight, IA_text,allRects, nbRects);
        SDL_RenderPresent(renderer);
        SDL_Delay(60);
    }

    
    *choix = bruit_map;
    *(choix+1) = bruit_poulet;

Quit:
    Mix_HaltChannel(-1);
    libereNum(num);
    Mix_FreeChunk(musique);
    Mix_FreeChunk(bip);
    
    Mix_CloseAudio();
    libereAllRects(allRects, nbRects);
    libereAllRects(coin_tab, 4);
    free(coin_tab);
    free(allRects);
    free(highestScore_tab);
    if (buttonOption) SDL_DestroyTexture(buttonOption);
    if (buttonPlay) SDL_DestroyTexture(buttonPlay);
    if (fondMenu) SDL_DestroyTexture(fondMenu);
    if (textureTitre) SDL_DestroyTexture(textureTitre);
    return choix;
}


int main(void){
    // Initiation des variables
    SDL_Window* window = NULL;
    SDL_Renderer *renderer = NULL;
    int statut = EXIT_FAILURE;
    int coin = 0;
    int score = 0;
    FILE* fichier = fopen("scoresAllTime.txt","r");
    if(fichier == NULL){
        fprintf(stderr,"Erreur ouverture du fichier\n");
        return 0;
    }
    fscanf(fichier, "Highest score: %d\nCoins: %d",&score, &coin);
    fclose(fichier);
    Mix_Chunk* play = NULL;
    int* result = malloc(sizeof(int)*3);

    // Initialise la fenêtre

    if(0 != SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        goto Quit;
    }
    window = SDL_CreateWindow("Jeu de le poulet", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1728, 972, SDL_WINDOW_SHOWN);
    if(window == NULL)
    {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s", SDL_GetError());
        goto Quit;
    }
    renderer = SDL_CreateRenderer(window, -1,SDL_RENDERER_PRESENTVSYNC);
    if(!renderer)
    {
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s", SDL_GetError());
        statut = EXIT_FAILURE;
        goto Quit;
    }
    if (Mix_Init(MIX_INIT_MP3 | MIX_INIT_OGG) == 0) {
        printf("Erreur Mix_Init : %s\n", Mix_GetError());
        goto Quit;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        fprintf(stderr, "Erreur SDL_mixer : %s\n", Mix_GetError());
        goto Quit;
    }
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        fprintf(stderr, "Erreur IMG_Init : %s\n", IMG_GetError());
        goto Quit;
    }

     
    statut = EXIT_SUCCESS;
    *(result+2) = 0;
    play = Mix_LoadWAV("Musique/play.wav");
    if (!play) {
        fprintf(stderr, "Erreur chargement son 'play.wav' : %s\n", Mix_GetError());
        goto Quit;
    }

    while(*(result+2) == 0){ //Pas d'arrêt du jeu --> Juste le joueur perd
        purchasedIA[0] = 0;
        purchasedIA[1] = 0;
        purchasedIA[2] = 0;
        purchasedIA[3] = 0;
        purchasedIA[4] = 0;
        purchasedIA[5] = 0;
        purchasedIA[6] = 0;
        purchasedIA[7] = 0;
        //Lancement du menu
        int* choix = menuSDL(renderer,play);
        
        if(*(choix+2) != 0){
            *(result+2) = 1;
        }
        else{
            //Lancement du jeu !
            result = mainGame(window, renderer,choix,result,purchasedIA);
            coin += *result;
            score = *(result+1);

            //Ecris le highestScore et nbCoin dans le fichier texte
            modifFichierScores(score,coin);
        }
        
    }

Quit:
    Mix_FreeChunk(play);
    if(renderer) SDL_DestroyRenderer(renderer);
    if(window) SDL_DestroyWindow(window);
    free(result);
    IMG_Quit();
    Mix_Quit();
    SDL_Quit();    
    return statut;
}

