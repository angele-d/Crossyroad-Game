#ifndef JEU_H
#define JEU_H

void test(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture_herbe, SDL_Texture* texture_herbe_fleurie, SDL_Texture* texture_souche ,SDL_Texture* texture_arbre, SDL_Texture* texture_caillou);
void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture);
int* sens_dep(int sens,int bond, int* coord);
int* deplacement(SDL_Renderer *renderer, int sens, int* coord,SDL_Texture *cuisse);
int* mainGame(SDL_Window* window, SDL_Renderer* renderer, int* choix,int* result);


#endif

