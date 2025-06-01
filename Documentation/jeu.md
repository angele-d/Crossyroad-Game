# Documentation – Fichier `jeu.c`

## Sommaire
- [fond](#fond)
- [sens_dep](#sens_dep)
- [deplacement](#deplacement)
- [mainGame](#maingame)


---

## fond

```c
void fond(SDL_Renderer *renderer,int i, int j ,SDL_Texture *texture);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  
Pour dessiner

- `i` : (int)  
Déplacement d'un élément du fond

- `j` : (int)  
Numéro (intervalle entre la dernière pièce et celle-ci) de la pièce déplacée

- `texture` : (SDL_Texture*)  
Image/pièce en question

#### Retour

- (void)  

#### Description

Affiche l'image dans sa nouvelle position déterminée par i et j


## sens_dep

```c
int* sens_dep(int sens,int bond, int* coord);
```
#### Paramètres

- `sens` : (int)  
Détermine le sens de déplacement
- `bond` : (int)  
Bond: de combien le poulet bouge ?
- `coord` : (int*)  
Coordonnées x,y, animation n°i

#### Retour

- (int*)  
Nouveau tableau x,y,animation n°i

#### Description

Met à jour les coordonnées du poulet


## deplacement

```c
int* deplacement(SDL_Renderer *renderer, int sens, int* coord,SDL_Texture *cuisse, int orientationPoulet, SDL_Texture* spriteTexture);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  
Pour dessiner
- `sens` : (int) 
Détermine le sens de déplacement

- `coord` : (int*)  
Coordonnées x,y,animation n°i,

- `cuisse` : (SDL_Texture*) 
Image/pièce en question

- `orientationPoulet` : (int)  
Direction dans laquelle le poulet va

- `spriteTexture` : (SDL_Texture*)  
Image du poulet qui correspond

#### Retour

- (int*)  
Nouveau tableau x,y,animation n°i


#### Description

Met à jour les coordonnées puis affiche la nouvelle situation

## mainGame

```c
int* mainGame(SDL_Window* window, SDL_Renderer* renderer, int* choix, int* result,int purchasedIA[]);
```
#### Paramètres

- `window` : (SDL_Window**)  
Fenêtre
- `renderer` : (SDL_Renderer*) 
Pour dessiner
- `choix` : (int*)  
Tableau: Biome choisi + Musique poulet choisie
- `result` : (int*) 
Tableau: Coin, score de la partie, si joueurs a appuyé sur echap
- `purshasedIA` : (int[]) 


#### Retour

- (int)  
Fin du programme

#### Description

Fonction principale qui affiche le fond, fait bouger le poulet avec le fond, prend en compte ce que fait le joueur, agit avec le temps
