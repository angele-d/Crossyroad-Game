# Documentation – Fichier `jeuSDL.c`

## Sommaire
- [removeTabVisu](#removetabvisu)
- [createvisu](#createvisu)
- [TabVisuY](#tabvisuy)
- [genereTabVisuMap](#generetabvisumap)
- [genereTabVisuLane](#generetabvisulane)
- [majTabVisu](#majtabvisu)
- [emptyTabVisu](#emptytabvisu)
- [addTabToTabVisu](#addtabtotabvisu)
- [tabVisuCopy](#tabvisucopy)
- [randomNb](#randomnb)
- [lanesSdlRondins](#lanessdlrondins)
- [lanesSdlRouteSimple](#lanessdlroutesimple)
- [laneSdlRiviereLylipad](#lanesdlrivierelylipad)
- [laneVisuSdlHerbe](#lanevisusdlherbe)
- [laneSdlHerbe](#lanesdlherbe)
- [laneSdlTrain](#lanesdltrain)
- [genereRect](#genererect)
- [genereSdlVoiture](#generesdlvoiture)
- [genereSdlRondin](#generesdlrondin)
- [genereSdlTrain](#generesdltrain)
- [removeTexture](#removetexture)
- [afficherPoulet](#afficherpoulet)

---

## removeTabVisu

```c
void removeTabVisu(TabVisu* tab);
```
#### Paramètres

- `tab` : (TabVisu*)  
Valeur x


#### Retour

- (void)  

#### Description

Free la tab mise en paramètre

## createVisu

```c
TabVisu* createVisu(void);
```
#### Paramètres

- (void)  

#### Retour

- (TabVisu*)  

#### Description

Crée une TabVisu

## TabVisuY

```c
int* TabVisuY(TabVisu* tab, int y);
```
#### Paramètres

- `tab` : (TabVisu*)  

- `y` : (int) 


#### Retour

- (int)  

#### Description

Renvoie la y-ième table de texture de la tab donnée en argument

## genereTabVisuMap

```c
TabVisu* genereTabVisuMap(Map* map, TabVisu* tab);
```
#### Paramètres

- `map` : (Map*)  
Map dont on veut la table de visualisation des textures aléatoires

- `tab` : (TabVisu*) 
GenereTabVisu à partir de map

#### Retour

- (TabVisu*)  
Table générée

#### Description
Renvoi la table des textures aléatoire de la map donnée en paramètre (NULL pour les lanes qui ne sont pas des prairies)


## genereTabVisuLane

```c
int* genereTabVisuLane(Lane* lane);
```
#### Paramètres

- `lane` : (Lane*)  
Lane dont on veut la table de visualisation des textures aléatoires

#### Retour

- (int*)  
Table des textures aléatoires


#### Description

Renvoi la liste des textures aléatoire: 
NULL = pas une lane prairie
0 = herbe, 
1 = herbe fleurie, 
2 = caillou, 
3 = arbre, 
4 = souche


## majTabVisu

```c
TabVisu* majTabVisu(TabVisu* tab, Lane* lane);
```
#### Paramètres

- `tab` : (TabVisu*)  
Tab à mettre à jour
- `lane` : (Lane*) 
Lane qu'on ajoute

#### Retour

- (TabVisu*)  
Tableau des textures aléatoires mises à jour

#### Description

Met à jour la table des textures:
Enlève la + ancienne lane et y ajoute une nouvelle = lane en paramètres

## emptyTabVisu

```c
bool emptyTabVisu(TabVisu* tab);
```
#### Paramètres

- `tab` : (TabVisu*)  

#### Retour

- (bool)  

#### Description

Vérifie si tab est vide ou non

## addTabToTabVisu

```c
TabVisu* addTabToTabVisu(int* tab, TabVisu* tabVisu);
```
#### Paramètres

- `tab` : (int*)  

- `tabVisu` : (tabVisu*) 


#### Retour

- (TabVisu*)  


#### Description

Renvoie une TabVisu à laquelle on a ajouté la tab mise en argument.


## tabVisuCopy

```c
TabVisu* tabVisuCopy(TabVisu* tab);
```
#### Paramètres

- `tab` : (TabVisu*)  

#### Retour

- (TabVisu*)  

#### Description

Créer une copie de tab

## randomNb

```c
int randomNb(int mod);
```
#### Paramètres

- `mod` : (int)  

#### Retour

- (int)  
Entier compris entre 0 et mod - 1


#### Description

Renvoie aléatoirement un nombre dans |[0,mod-1]| avec la même probabilité (utile pour les obstacles caillou ou arbre)


## lanesSdlRondins

```c
int lanesSdlRondins(SDL_Renderer* renderer, int i, int j, int r, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, SDL_Texture* texture_rondin1, SDL_Texture* texture_rondin2, SDL_Texture* texture_rondin3);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  

- `i` : (int)  
Défilement de l'image
- `j` : (int)  
Position lane par rapport à la 1ere
- `r` : (int) 

- `textureDecor` : (SDL_Texture*)   
Spritesheet des décors
- `lane` : (Lane*)   
Lane qu'on ajoute
- `pouletSurLane` : (bool)  
True si poulet sur la lane qu'on génère
- `numTuilePoulet` : (int)    
Numéro de la tuile où est le poulet
- `offsetX` : (int)  
Coordonnées pour textures du poulet
- `spriteTexture` : (SDL_Texture*)   
Spritesheet pour le poulet
- `delais` : (int)  
Délais de l'animation du poulet actuel
- `orientationPoulet` : (int)  
Orientation actuelle du poulet
- `texture_rondin1` : (SDL_Texture*)  
Textures de rondins de longueur 1
- `texture_rondin2` : (SDL_Texture*)  
Textures de rondins de longueur 2
- `texture_rondin3` : (SDL_Texture*)  
Textures de rondins de longueur 3

#### Retour

- (int)  
Situation du poulet (animation)


#### Description

Affiche l'image de la lane mise en paramètre (pour rivière avec rondins)


## lanesSdlRouteSimple

```c
int lanesSdlRouteSimple(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int offsetXD, int offsetYD, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin);
```
#### Paramètres


- `renderer` : (SDL_Renderer*)  

- `i` : (int)  
Défilement de l'image
- `j` : (int)  
Position lane par rapport à la 1ere
- `r` : (int) 

- `textureDecor` : (SDL_Texture*)   
Spritesheet des décors
- `offsetXD` : (int)  

- `offsetYD` : (int)  

- `pouletSurLane` : (bool)  
True si poulet sur la lane qu'on génère
- `numTuilePoulet` : (int)    
Numéro de la tuile où est le poulet
- `texture_piece` : (SDL_Texture*)  
Texture des pièces
- `tabPiece` : (bool*)  
Tableau positions des pièces sur les lanes
- `offsetX` : (int)  
Coordonnées pour textures du poulet
- `spriteTexture` : (SDL_Texture*)   
Spritesheet pour le poulet
- `delais` : (int)  
Délais de l'animation du poulet actuel
- `orientationPoulet` : (int)  
Orientation actuelle du poulet
- `coin` : (int)  
Nombre de coin récoltés


#### Retour

- (int)  
Situation du poulet (animation)


#### Description

Affiche l'image de la lane mise en paramètre (pour routes qui se décomposent en un seul morceaux (fin de route multiple et route unique))


## laneSdlRiviereLylipad

```c
int laneSdlRiviereLylipad(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, Lane* lane, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  

- `i` : (int)  
Défilement de l'image
- `j` : (int)  
Position lane par rapport à la 1ere
- `textureDecor` : (SDL_Texture*)   
Spritesheet des décors
- `lane` : (Lane*)

- `pouletSurLane` : (bool)  
True si poulet sur la lane qu'on génère
- `numTuilePoulet` : (int)    
Numéro de la tuile où est le poulet
- `texture_piece` : (SDL_Texture*)  
Texture des pièces
- `tabPiece` : (bool*)  
Tableau positions des pièces sur les lanes
- `offsetX` : (int)  
Coordonnées pour textures du poulet
- `spriteTexture` : (SDL_Texture*)   
Spritesheet pour le poulet
- `delais` : (int)  
Délais de l'animation du poulet actuel
- `orientationPoulet` : (int)  
Orientation actuelle du poulet
- `coin` : (int)  
Nombre de coin récoltés


#### Retour

- (int)  
Situation du poulet (animation)

#### Description

Affiche l'image de la lane donnée en argument (pour lane lylipad)

## laneVisuSdlHerbe

```c
int* laneVisuSdlHerbe(Lane* lane);
```
#### Paramètres

- `lane` : (Lane*)  
Lane de prairie

#### Retour

- (int*)  
Tableau de taille VIEWLENGTH contenant les valeurs 
1 ou 2 (si c'est herbe ou herbe fleurie)
3 ou 4 (si obstacle = caillou ou arbre)

#### Description

Pour un lane donnée, permet de fixer les textures de la lane aléatoirement.

## laneSdlHerbe

```c
int laneSdlHerbe(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, int* tabVisu, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  
Pour dessiner
- `i` : (int)  
Défilement de l'image
- `j` : (int)  
Position lane par rapport à la 1ere
- `textureDecor` : (SDL_Texture*)   
Spritesheet des décors
- `tabVisu` : (int*)  
Tableau créé par laneVisuSdlHerbe pour la lane qu'on veut générer
- `pouletSurLane` : (bool)  
True si poulet sur la lane qu'on génère
- `numTuilePoulet` : (int)    
Numéro de la tuile où est le poulet
- `texture_piece` : (SDL_Texture*)  
Texture des pièces
- `tabPiece` : (bool*)  
Tableau positions des pièces sur les lanes
- `offsetX` : (int)  
Coordonnées pour textures du poulet
- `spriteTexture` : (SDL_Texture*)   
Spritesheet pour le poulet
- `delais` : (int)  
Délais de l'animation du poulet actuel
- `orientationPoulet` : (int)  
Orientation actuelle du poulet
- `coin` : (int)  
Nombre de coin récoltés


#### Retour

- (int)  
Situation du poulet (animation)

#### Description

Affiche l'image de la lane donnée en argument (pour lane prairie)

## laneSdlTrain

```c
int laneSdlTrain(SDL_Renderer* renderer, int i, int j, SDL_Texture* textureDecor, bool pouletSurLane, int numTuilePoulet, SDL_Texture* texture_piece, bool* tabPiece, int offsetX, SDL_Texture* spriteTexture, int delais, int orientationPoulet, int coin, Poulet** list_IA, int nb_IA, int* num_IA);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  
Pour dessiner
- `i` : (int)  
Défilement de l'image
- `j` : (int)  
Position lane par rapport à la 1ere
- `textureDecor` : (SDL_Texture*)   
Spritesheet des décors
- `pouletSurLane` : (bool)  
True si poulet sur la lane qu'on génère
- `numTuilePoulet` : (int)    
Numéro de la tuile où est le poulet
- `texture_piece` : (SDL_Texture*)  
Texture des pièces
- `tabPiece` : (bool*)  
Tableau positions des pièces sur les lanes
- `offsetX` : (int)  
Coordonnées pour textures du poulet
- `spriteTexture` : (SDL_Texture*)   
Spritesheet pour le poulet
- `delais` : (int)  
Délais de l'animation du poulet actuel
- `orientationPoulet` : (int)  
Orientation actuelle du poulet
- `coin` : (int)  
Nombre de coin récoltés
- `list_IA` : (Poulet**)  

- `nb_IA` : (int)  

- `num_IA` : (int*)  

#### Retour

- (int)  
Situation du poulet (animation)

#### Description

Affiche l'image de la lane donnée en argument (pour les lanes de rail de train)

## genereRect

```c
SDL_Rect genereRect(int i, int j, int r, int k);
```
#### Paramètres

- `i` : (int)  

- `j` : (int)  

- `r` : (int)  

- `k` : (int)  

#### Retour

- (SDL_Rect)  


#### Description

Renvoie un SDL_Rect pour les coordonnées de la tile données en arguments.


## genereSdlVoiture

```c
void genereSdlVoiture(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_voiture, int i, int j);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  
Pour dessiner
- `texture_voiture` : (SDL_Texture*)  
Texture des voitures
- `i` : (int)  
Scrolling
- `j` : (int)  
Numéro de la lane

#### Retour

- (void)  

#### Description

Permet d'afficher les voitures sur une lane


## genereSdlRondin

```c
void genereSdlRondin(SDL_Renderer* renderer, Lane* lane, SDL_Texture* texture_rondin, int i, int j);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  
Pour dessiner
- `lane` : (Lane*)  
Texture des pièces
- `texture_rondin` : (SDL_Texture*)   
Spritesheet pour le rondin
- `i` : (int)  
Défilement de l'image
- `j` : (int)  
Position lane par rapport à la 1ere

#### Retour

- (void)  

#### Description

Permet d'afficher les rondins sur une lane


## genereSdlTrain

```c
void genereSdlTrain(SDL_Renderer* renderer, SDL_Texture* texture_wagon, int i, int j, int coord);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  
Pour dessiner
- `texture_wagon` : (SDL_Texture*)   
Spritesheet pour le train
- `i` : (int)  
Défilement de l'image
- `j` : (int)  
Position lane par rapport à la 1ere
- `coord` : (int)  

#### Retour

- (void)  

#### Description

Permet d'afficher les trains

## removeTexture

```c
void removeTexture(SDL_Texture* texture);
```
#### Paramètres

- `texture` : (SDL_Texture*)   

#### Retour

- (void)  

#### Description

Détruit la texture SDL donnée en argument

## afficherPoulet

```c
int afficherPoulet(SDL_Renderer * renderer, int offsetX, int orientationPoulet, int delais, SDL_Texture* spriteTexture, SDL_Rect cuisse_rect);
```
#### Paramètres

- `renderer` : (SDL_Renderer*)  
Pour dessiner
- `offsetX` : (int)  
Coordonnées pour textures du poulet
- `orientationPoulet` : (int)  
Orientation actuelle du poulet
- `delais` : (int)  
Délais de l'animation du poulet actuel
- `spriteTexture` : (SDL_Texture*)   
Spritesheet pour le poulet
- `cuisse_rect` : (SDL_Rect)  


#### Retour

- (int)  
Situation du poulet (animation)

#### Description

Affiche le poulet selon la situation
