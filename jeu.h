#ifndef JEU_H
#define JEU_H

#define SPRITEWIDTH 30
#define SPRITEHEIGHT 45

void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture);
int* sens_dep(int sens,int bond, int* coord);
int* deplacement(SDL_Renderer *renderer, int sens, int* coord,SDL_Texture *cuisse, int orientationPoulet, SDL_Texture* spriteTexture);
int* mainGame(SDL_Window* window, SDL_Renderer* renderer, int* choix,int* result);


#endif

