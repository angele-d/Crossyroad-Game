# Documentation – Fichier `menuSDL.c`

## Sommaire
- [checkRectAtPos](#checkrectatpos)
- [libereNum](#liberenum)
- [addRect](#addrect)
- [remplaceRect](#remplacerect)
- [drawRects](#drawrects)
- [libereAllRects](#libereallrects)
- [drawPurshasedIA](#drawpurshasedia)
- [makeIATextures](#makeiatextures)
- [makeIADestroyTextures](#makeiadestroytextures)
- [prix_poulet](#prix_poulet)
- [affiche_coin](#affiche_coin)
- [gestion_coin](#gestion_coin)
- [affiche_HighestScore](#affiche_highestscore)
- [modifFichierScores](#modiffichierscores)
- [menuSDL](#menusdl)
- [main](#main)

---

## checkRectAtPos

```c
int checkRectAtPos(SDL_Point click, RectInfo allRects[], int nbRects);
```
#### Paramètres

- `click` : (SDL_Point)  
Clique du joueur
- `allRects` : (RectInfo[])  
Liste rectangles qui peuvent avoir des cliques
- `nbRects` : (int)  
Nombre de rectangles dans allRects


#### Retour

- (int)  
Indice rectangle

#### Description

Verifie s'il y a un rectangle au niveau du point click


## libereNum

```c
void libereNum(SDL_Texture* num[]);
```
#### Paramètres

- `num` : (SDL_Texture*)

#### Retour

- (void)  

#### Description

Libère les textures

## addRect

```c
RectInfo* addRect(SDL_Rect rect, SDL_Rect sprite, SDL_Texture* texture, RectInfo allRects[]);
```
#### Paramètres

- `rect` : (SDL_Rect)  
L'endroit sur le menu où afficher la texture
- `sprite` : (SDL_Rect)  
Endroit de la spritesheet à afficher
- `texture` : (SDL_Texture*)  
Texture associée
- `allRects` : (RectInfo[])  
Liste des rects à afficher

#### Retour

- (RectInfo*)  
Liste à jour

#### Description

Ajoute un rectangle au tableau global allRects


## remplaceRect

```c
void remplaceRect(SDL_Rect rect, SDL_Rect sprite, SDL_Texture* texture, int nbRects, RectInfo allRects[]);
```
#### Paramètres

- `rect` : (SDL_Rect)  
L'endroit sur le menu où afficher la texture
- `sprite` : (SDL_Rect)  
Endroit de la spritesheet à afficher
- `texture` : (SDL_Texture*)  
Texture associée
- `nbRects` : (int)  
Nombre de rects dans allRects
- `allRects` : (RectInfo[])  
Liste des rects à afficher


#### Retour

- (void)  
 

#### Description

Crée l'animation des poulet sur le menu 

## drawRects
```c
void drawRects(SDL_Renderer* renderer, RectInfo* allRects, int nbRects);
```

#### Paramètres

- `renderer` : (SDL_Renderer*)  
Rendu SDL

- `allRects` : (RectInfo*)   
Liste des rectangles

- `nbRects` : (int)   
Taille de la liste

#### Retour

- (void)

#### Description
Affiche tous les rectangles à l’écran.

## libereAllRects

```c
void libereAllRects(RectInfo* allRects, int nbRects);
```
#### Paramètres

- `allRects` : (RectInfo*)  
Liste des rectangles

- `nbRects` : (int)  
Taille des rectangles

#### Retour

- (void)  

#### Description

Libère les rectangles

## drawPurshasedIA

```c
void drawPurshasedIA(SDL_Renderer* renderer, int rendererHeight, RectInfo allRects[]);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  

- `rendererHeight` : (int)  
Hauteur du rectangle
- `allRects` : (RectInfo[])  
Liste des rectangles

#### Retour

- (void)  

#### Description

Dessine poulets à acheter

## makeIATextures

```c
void makeIATextures(int rendererWidth, int rendererHeight, int offsetX, int spriteWidth,int offsetY,int spriteHeight, SDL_Texture* IA_tab[],RectInfo allRects[],int nbRects);
```
#### Paramètres

- `rendererWidth` : (int)  

- `rendererHeight` : (int)  

- `offsetX` : (int)  

- `spriteWidth` : (int)  

- `offsetY` : (int)  

- `spriteHeight` : (int)  

- `IA_tab` : (SDL_Texture*)  

- `allRects` : (RectInfo[])  

- `nbRects` : (int)  


#### Retour

- (void)  

#### Description

Crée textures poulet IA

## makeIADestroyTextures

```c
void makeIADestroyTextures(SDL_Renderer* renderer, int rendererWidth, int rendererHeight,RectInfo allRects[]);
```

#### Paramètres

- `renderer` : (SDL_Renderer*)  

- `rendererWidth` : (int)  

- `rendererHeight` : (int)  

- `allRects` : (RectInfo[])  



#### Retour

- (void)  

#### Description

Crée textures de destruction des poulet IA

## prix_poulet

```c
void prix_poulet(int rendererWidth, int rendererHeight, SDL_Texture* num[],RectInfo allRects[]);
```

#### Paramètres

- `rendererWidth` : (int)  

- `rendererHeight` : (int)  

- `num` : (SDL_Texture*)  

- `allRects` : (RectInfo[])  


#### Retour

- (void)  

#### Description

Crée textures des prix

## affiche_coin

```c
void affiche_coin(int coin,SDL_Texture* num[],int rendererWidth,RectInfo coin_tab[]);
```
#### Paramètres

- `coin` : (int)

- `num` : (SDL_Texture*)

- `rendererWidth` : (int)

- `coin_tab` : (RectInfo[])


#### Retour

- (void)  


#### Description

Affiche les textures de l'argent

## gestion_coin

```c
int gestion_coin(int coin, int action, int prix);
```
#### Paramètres

- `coin` : (int)  

- `action` : (int)  

- `prix` : (int)  

#### Retour

- (int)  


#### Description

Nombre de coin que le joueur a après chaque action

## affiche_HighestScore

```c
void affiche_HighestScore(int highestScore, SDL_Texture* num[], RectInfo highestScore_tab[]);
```
#### Paramètres

- `highestScore` : (int)  

- `num` : (SDL_Texture*)  

- `highestScore_tab` : (RectInfo[])  


#### Retour

- (void)  


#### Description

Donne le meilleur score du joueur


## modifFichierScores

```c
void modifFichierScores(int score, int coin);
```
#### Paramètres

- `score` : (int)  

- `coin` : (int)  

#### Retour

- (void)  

#### Description

Modifie le fichier scores

## menuSDL

```c
int* menuSDL(SDL_Renderer* renderer,Mix_Chunk* play);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  

- `play` : (Mix_Chunk*)  

#### Retour

- (int*)
Choix de la map et bruit du poulet

#### Description

Affiche le menu et gère toutes les actions dessus

## main

```c
int main(void);
```
#### Paramètres

(void)

#### Retour

- (int)  


#### Description

Fonction main
