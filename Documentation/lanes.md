# Documentation – Fichier `lanes.c`

## Sommaire
- [generePrairie](#genereprairie)
- [genereTrain](#generetrain)
- [genereRiviereLylipad](#genererivierelylipad)
- [speedProba](#speedproba)
- [spacingProba](#spacingproba)
- [lenObstacleProba](#lenobstacleproba)
- [laneProba](#laneproba)
- [genereRoute](#genereroute)
- [genereRondins](#genererondins)
- [getFirstVide](#getfirstvide)
- [getPlusPetit](#getpluspetit)
- [getPlusGrand](#getplusgrand)
- [updateLane](#updatelane)
- [updateMap](#updatemap)
- [reverseObstacle](#reverseobstacle)
- [coordToObstacle](#coordstoobstacle)
- [laneY](#laney)
- [mapY](#mapy)
- [tabBoolCopy](#tabboolcopy)
- [tabIntCopy](#tabintcopy)
- [tabFloatCopy](#tabfloatcopy)
- [mapCopy](#mapcopy)
- [avancement](#avancement)
- [starterLane](#starterlane)
- [startMap](#startmap)
- [fond_defil](#fond_defil)

---

## generePrairie

```c
Lane* generePrairie(Map* map,int score);
```
#### Paramètres

- `map` : (Map*)  
Map du jeu en cours
- `score` : (int)  
Score du jeu en cours

#### Retour

- (Lane*)  
Lane de type 'p'  

#### Description

Génère une lane de prairie. Contient:
    - arbres générés aléatoirement à une probabilité (rand()%(LANELENGTH - (score/300)))
    - coin générés aléatoirement à une probabilité (3*LANELENGTH)

## genereTrain

```c
Lane* genereTrain(void);
```
#### Paramètres

- (void)

#### Retour

- (Lane*)  
Lane de type 't'  

#### Description

 Génère une lane de rail de train
    - On ne prend pas compte de la quantité de rails présents auparavant
    - On ne prend pas compte des lanes précédentes 

## genereRiviereLylipad

```c
Lane* genereRivièreLylipad(Map* map);
```
#### Paramètres

- `map` : (Map*)  
Map du jeu en cours

#### Retour

- (Lane*)  
Lane de type 'l'  

#### Description

Génère une lane de rivière de lylipads
    - lylipads générés aléatoirement à une probabilité choisie (rand()%5)
    - coin générés aléatoirement à une probabilité choisie (rand()%6)

## speedProba

```c
int speedProba(char laneType);
```
#### Paramètres

- `laneType` : (char)  
Type de lane

#### Retour

- (int)  
Vitesse 

#### Description

Renvoie une vitesse selon une probabilité

## spacingProba

```c
int spacingProba(char laneType);
```
#### Paramètres

- `laneType` : (char)  
Type de lane

#### Retour

- (int)  
Spacing 

#### Description

Renvoie un espace selon une probabilité

## lenObstacleProba

```c
int lenObstacleProba(void);
```
#### Paramètres

- (void)  

#### Retour

- (int)  
Longueur obstacle 

#### Description

Renvoie la taille de l'obstacle selon une probabilité

## laneProba

```c
char laneProba(Map* map);
```
#### Paramètres

- `map` : (Map*)  
Map du jeu en cours

#### Retour

- (char)  
Type de la lane 

#### Description

Renvoie un type de lane selon une probabilité


## genereRoute

```c
Lane* genereRoute(Map* map)
```

#### Paramètres

- `map` : (Map*)  
Map du jeu en cours

#### Retour

- (Lane*)  
Lane de route

#### Description

Genere une lane de route  
    - voiture 1case
    - voiture 2cases
    - camion 3cases
    3 vitesses : VitesseA, VitesseB, VitesseC
    3 spacings : SpacingA, SpacingB, SpacingC

## genereRondins

```c
Lane* genereRondins(Map* map);
```

#### Paramètres

- `map` : (Map*)  
Map du jeu en cours

#### Retour

- (Lane*)  
Lane de rondins

#### Description

Genere une lane de rivière avec des rondins en mouvement
    3 tailles d'obstacle
    3 vitesses : VitesseA, VitesseB, VitesseC
    3 spacings : SpacingA, SpacingB, SpacingC


## getFirstVide

```c
int getFirstVide(float* tab);
```
#### Paramètres

- `tab` : (float*)  

#### Retour

- (int)  
Indice

#### Description

Renvoie la 1ere case du tableau égale à -1

## getPlusPetit

```c
int getPlusPetit(float* tab);
```
#### Paramètres

- `tab` : (float*)  

#### Retour

- (int)  
Indice

#### Description

Renvoie la + petite coordonnée positive

## getPlusGrand

```c
int getPlusGrand(float* tab);
```
#### Paramètres

- `tab` : (float*)  

#### Retour

- (int)  
Indice

#### Description

Renvoie la + grande coordonnée positive


## updateLane

```c
void updateLane(Lane* l ,int time);
```
#### Paramètres

- `l` : (Lane*)  

- `time` : (int)  

#### Retour

- (void)  

#### Description

Modifier les coordonnées d'une lane qui est en mouvement (rondins, train, voiture)

## updateMap

```c
void updateMap(Lane* l ,int time);
```
#### Paramètres

- `l` : (Lane*)  

- `time` : (int)  

#### Retour

- (void)  

#### Description

Modifier une map en faisant évoluer ses lanes

## reverseObstacle

```c
bool* reverseObstacle(bool* tabBool);
```
#### Paramètres

- `tabBool` : (bool*)  

#### Retour

- (bool*)  

#### Description

Tableau où True devient False et inversement

## coordsToObstacle

```c
void coordsToObstacle(Lane* lane);
```
#### Paramètres

- `lane` : (Lane*)  

#### Retour

- (void)  

#### Description

Transforme les coords du tableau coords en un tableau à noter dans obstacle pour la transition dans terminal.c

## laneY

```c
Lane* laneY(Map* map,int y);
```
#### Paramètres

- `map` : (Map*)  

- `y` : (int)  

#### Retour

- (Lane*)  

#### Description

Renvoie lane y de la map 

## mapY

```c
Map* mapY(Map* map,int y);
```
#### Paramètres

- `map` : (Map*)  

- `y` : (int)  

#### Retour

- (Map*)  

#### Description

Donne la map de la lane y

## tabBoolCopy

```c
bool* tabBoolCopy(bool* tab);
```

#### Paramètres

- `tab` : (bool*)  


#### Retour

- (bool*)  

#### Description

Crée une copie indépendante d'un tableau de bool

## tabIntCopy

```c
int* tabIntCopy(int* tab);
```

#### Paramètres

- `tab` : (int*)  


#### Retour

- (int*)  

#### Description

Crée une copie indépendante d'un tableau de int

## tabFloatCopy

```c
float* tabFloatCopy(float* tab);
```

#### Paramètres

- `tab` : (float*)  


#### Retour

- (float*)  

#### Description

Crée une copie indépendante d'un tableau de float

## mapCopy

```c
Map* mapCopy(Map* map);
```

#### Paramètres

- `map` : (Map*)  

#### Retour

- (Map*)  

#### Description

Crée une copie indépendante d'une map

## avancement

```c
void avancement(Map* map);
```

#### Paramètres

- `map` : (Map*)  
Map actuelle

#### Retour

- (void)  

#### Description

Met à jour les positions des rondins et des voitures

## starterLane

```c
Lane* starterLane(void);
```

#### Paramètres

- (void)  

#### Retour

- (Lane*)  

#### Description

Renvoie lane de départ

## startMap

```c
Map* startMap(int nbLanesPerMap);
```

#### Paramètres

- `nbLanesPerMap` : (int)  
Nombre de lanes dans la map

#### Retour

- (Map*)  

#### Description

Renvoie map de début de jeu

## fond_defil

```c
Map* fond_defil(Map *map,int score);
```
#### Paramètres

- `map` : (Map*)  
Map du jeu en cours
- `score` : (int)  
Score du jeu en cours

#### Retour

- (Map*)  

#### Description

Ajoute une nouvelle lane et supprime la dernière puis met à jour l'affichage