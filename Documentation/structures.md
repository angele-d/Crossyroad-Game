# Documentation – Fichier `structures.c`

## Sommaire
- [emptyMap](#emptymap)
- [emptyLane](#emptylane)
- [createCoords](#createcoords)
- [createLane](#createlane)
- [createMap](#createmap)
- [addLaneToMap](#addlanetomap)
- [removeLane](#removelane)
- [removeLaneFromMap](#removelanefrommap)
- [removeMap](#removemap)
- [printLane](#printlane)
- [printMap](#printmap)

---

## emptyMap

```c
bool emptyMap(Map* map);
```
#### Paramètres

- `map` : (Map*)  


#### Retour

- (bool)  

#### Description

Verifie si map est vide

## emptyLane

```c
bool emptyLane(Lane* lane);
```
#### Paramètres

- `lane` : (Lane*)  

#### Retour

- (bool)  

#### Description

Verifie si lane est vide

## createCoords

```c
float* createCoords(float intervalle);
```
#### Paramètres

- `intervalle` : (float)

#### Retour

- (float*)  

#### Description

Crée les coordonnées de chaque lane

## createLane

```c
Lane* createLane(char type, bool direction, int speed, int spacing,int length, bool* coin, bool* obstacle);
```
#### Paramètres

- `type` : (char)  
Type de la lane
- `direction` : (bool)  
0 ou 1 selon gauche,droite
- `speed` : (int)  
Vitesse
- `spacing` : (int)  
Espace entre obstacles
- `length` : (int)  
Taille obstacle
- `coin` : (bool*)  
Position des coin
- `obstacle` : (bool*)  
Position des obstacles

#### Retour

- (Lane*)  
Nouvelle lane

#### Description

Crée une lane

## createMap

```c
Map* createMap(void);
```
#### Paramètres

- (void)

#### Retour

- (Map*)  
 
#### Description

Crée une map

## addLaneToMap
```c
Map* addLaneToMap(Map* map, Lane* lane);
```

#### Paramètres

- `map` : (Map*)  

- `lane` : (Lane*)   
Lane à ajouter à map

#### Retour

- (Map*)
Map modifiée

#### Description

Ajoute une lane dans une map

## removeLane

```c
void removeLane(Lane* lane);
```
#### Paramètres

- `lane` : (Lane*)  

#### Retour

- (void)  

#### Description

Libère la lane

## removeLaneFromMap

```c
void removeLaneFromMap(Map* map);
```
#### Paramètres

- `map` : (Map*)  

#### Retour

- (void)  

#### Description

Retire la dernière lane de la map et la libère

## removeMap

```c
void removeMap(Map* map);
```
#### Paramètres

- `map` : (Map*)  

#### Retour

- (void)  

#### Description

Libère la map

## printLane

```c
void printLane(Lane* lane);
```
#### Paramètres

- `lane` : (Lane*)  

#### Retour

- (void)  

#### Description

Affiche la lane

## printMap

```c
void printMap(Map* map);
```
#### Paramètres

- `map` : (map*)  

#### Retour

- (void)  

#### Description

Affiche la map
