#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

int dedans(SDL_Point click, SDL_Rect* list){
    for(int i = 0 ; i < 8 ; i++){
        if(SDL_PointInRect(&click, &list[i])){
            return i;
        }
    }
    return 0;
}

int* option(SDL_Renderer* renderer, SDL_Texture* fondMenu,SDL_Event event, int bruit_poulet,int bruit_map){
    Mix_Chunk *boing1 = Mix_LoadWAV("Musique/boing1.wav");
    Mix_Chunk *boing2 = Mix_LoadWAV("Musique/boing2.wav");
    Mix_Chunk *boing3 = Mix_LoadWAV("Musique/boing3.wav");
    Mix_Chunk *map1 = Mix_LoadWAV("Musique/map1.wav");
    Mix_Chunk *map2 = Mix_LoadWAV("Musique/map2.wav");
    Mix_Chunk *map3 = Mix_LoadWAV("Musique/map3.wav");
    SDL_Texture* text = IMG_LoadTexture(renderer, "templatesMenu/menu.png");
    SDL_Texture* im_map1 = IMG_LoadTexture(renderer, "templatesMenu/fond_menu_son_1.png");
    SDL_Texture* im_map2 = IMG_LoadTexture(renderer, "templatesMenu/fond_menu_son_2.png");
    SDL_Texture* im_map3 = IMG_LoadTexture(renderer, "templatesMenu/fond_menu_son_3.png");
    SDL_Texture* im_poulet1 = IMG_LoadTexture(renderer, "templatesMenu/fond_menu_son_poulet_1.png");
    SDL_Texture* im_poulet2 = IMG_LoadTexture(renderer, "templatesMenu/fond_menu_son_poulet_2.png");
    SDL_Texture* im_poulet3 = IMG_LoadTexture(renderer, "templatesMenu/fond_menu_son_poulet_3.png");
    SDL_Texture* im_poulet4 = IMG_LoadTexture(renderer, "templatesMenu/fond_menu_son_poulet_4.png");
    SDL_Rect* rect_list = malloc(sizeof(SDL_Rect)*8);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer,fondMenu,NULL,NULL);

    int rendererWidth, rendererHeight; //Taille du renderer
    SDL_GetRendererOutputSize(renderer, &rendererWidth, &rendererHeight);

    for(int i = 0 ; i < 7 ; i++){
        if(i<3){
            *(rect_list + i) = (SDL_Rect){400 + i*300,2*rendererHeight/8,100,100};
            if(i == 0){
                SDL_RenderCopy(renderer,im_map1, NULL, &rect_list[i]);
            }
            else if(i == 1){
                SDL_RenderCopy(renderer,im_map2, NULL, &rect_list[i]);
            }
            else if(i == 2){
                SDL_RenderCopy(renderer,im_map3, NULL, &rect_list[i]);
            }
        }
        else{
            *(rect_list + i) = (SDL_Rect){400 + (i-3)*300,4*rendererHeight/8,100,100};
            if(i == 3){
                SDL_RenderCopy(renderer,im_poulet1, NULL, &rect_list[i]);
            }
            else if(i == 4){
                SDL_RenderCopy(renderer,im_poulet2, NULL, &rect_list[i]);
            }
            else if(i == 5){
                SDL_RenderCopy(renderer,im_poulet3, NULL, &rect_list[i]);
            }
            else{
                SDL_RenderCopy(renderer,im_poulet4, NULL, &rect_list[i]);
            }
        }
    }
    *(rect_list + 7) = (SDL_Rect){rendererWidth/2-100,4*rendererHeight/5,200,200}; //Retour à la page d'accueil
    SDL_RenderCopy(renderer,text, NULL, &rect_list[7]);

    //Ajout des textes pour décrire les options
    SDL_Rect rect_biome = {rendererWidth/2-150,rendererHeight/8,300,100};
    SDL_Texture* texture_biome = IMG_LoadTexture(renderer,"templatesMenu/ecritureBiomes.png");
    if(texture_biome == NULL){fprintf(stderr,"Problème image du texture_biome\n"); return NULL;}
    SDL_RenderCopy(renderer, texture_biome, NULL, &rect_biome);
    SDL_Rect rect_SonsPoulets = {rendererWidth/2-200,rendererHeight*3/8,400,100};
    SDL_Texture* texture_SonsPoulets = IMG_LoadTexture(renderer,"templatesMenu/ecritureSonsPoulet.png");
    if(texture_SonsPoulets == NULL){fprintf(stderr,"Problème image du texture_SonsPoulets\n"); return NULL;}
    SDL_RenderCopy(renderer, texture_SonsPoulets, NULL, &rect_SonsPoulets);

    int leave = 0;
    int canals = -1;
    int* optionChoice = malloc(sizeof(int)*2);
    SDL_RenderPresent(renderer);
    while(leave == 0){
        SDL_PollEvent(&event);
        if(event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
            leave = 1;
        if(event.type == SDL_MOUSEBUTTONDOWN){//Bouton de la souris pressee
            if(event.button.button == SDL_BUTTON_LEFT && event.button.state == SDL_PRESSED){
                SDL_Point click = {event.button.x,event.button.y};
                if(canals >= 0 && Mix_Playing(canals))
                    Mix_HaltChannel(canals);
                switch (dedans(click,rect_list)){
                case 3:
                    canals = Mix_PlayChannel(-1, boing1, 0);
                    bruit_poulet = 1;
                    break;
                case 4:
                    canals = Mix_PlayChannel(-1, boing2, 0);
                    bruit_poulet = 2;
                    break;
                case 5:
                    canals = Mix_PlayChannel(-1, boing3, 0);
                    bruit_poulet = 3;
                    break;
                case 6: // Pas de son pour le poulet qui se déplace
                    bruit_poulet = 0;
                    break;
                case 0:
                    canals = Mix_PlayChannel(-1, map1, 0);
                    bruit_map = 1;
                    break;
                case 1:
                    canals = Mix_PlayChannel(-1, map2, 0);
                    bruit_map = 2;
                    break;
                case 2:
                    canals = Mix_PlayChannel(-1, map3, 0);
                    bruit_map = 3;
                    break;
                case 7:
                    leave = 1;
                    break;
                default:
                    break;
                }
            }
        }
    }
    *optionChoice = bruit_poulet;
    *(optionChoice+1) = bruit_map;
    Mix_FreeChunk(boing1);
    Mix_FreeChunk(boing2);
    Mix_FreeChunk(boing3);
    Mix_FreeChunk(map1);
    Mix_FreeChunk(map2);
    Mix_FreeChunk(map3);
    SDL_DestroyTexture(text);
    free(rect_list);
    SDL_DestroyTexture(im_map1);
    SDL_DestroyTexture(im_map2);
    SDL_DestroyTexture(im_map3);
    SDL_DestroyTexture(im_poulet1);
    SDL_DestroyTexture(im_poulet2);
    SDL_DestroyTexture(im_poulet3);
    SDL_DestroyTexture(im_poulet4);
    SDL_DestroyTexture(texture_biome);
    SDL_DestroyTexture(texture_SonsPoulets);
    return optionChoice;
}
