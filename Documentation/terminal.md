# Documentation – Fichier `terminal.c`

## Sommaire
- [coin](#coin)
- [coinObt](#coinObt)
- [mort](#mort)
- [obstaType](#obstatype)
- [couleur](#couleur)
- [deplacement](#deplacement)
- [droit](#droit)
- [afficher_bande_de_couleur](#afficher_bande_de_couleur)
- [menu](#menu)
- [main](#main)

---

## coin

```c
void coin(Lane* lane, int i);
```
#### Paramètres

- `lane` : (Lane*)  

- `i` : (int)  


#### Retour

- (void)  

#### Description

Affiche les coins sur la map :
-> Prend en compte le tableau de coin dans lane

## coinObt

```c
int coinObt(Map* map,int x,int y,int coin);
```
#### Paramètres

- `map` : (Map*)  

- `x` : (int)  

- `y` : (int)  

- `coin` : (int)  


#### Retour

- (int)  

#### Description

Met à jour le nombre de coin
-> Regarde s'il y a un coin à la position où le poulet se trouve

## mort

```c
bool mort(Map* map,int x,int y);
```
#### Paramètres

- `map` : (Map*)

- `x` : (int)

- `y` : (int)


#### Retour

- (bool)  

#### Description

Vérifie si le poulet n'est pas mort avant de reprendre la partie

## obstaType

```c
void obstaType(int i,Lane *lane);
```
#### Paramètres

- `i` : (int)  

- `lane` : (Lane*)  

#### Retour

- (void)

#### Description

Affiche obstacles sur la map

## couleur

```c
int couleur(Lane *lane);
```
#### Paramètres

- `lane` : (Lane*)  


#### Retour

- (int)  
Couleur sous forme de int

#### Description

Associe le type de la map à une couleur

## deplacement

```c
void deplacement(int x, int y,Map *map);
```
#### Paramètres

- `x` : (int)

- `y` : (int)

- `map` : (Map*)


#### Retour

- (void)  
 
#### Description

Fait l'affichage de la map avec le poulet au bon endroit

## droit
```c
int droit(Map* map,int x,int y,int sens);
```

#### Paramètres

- `map` : (Map*)  

- `x` : (int)   

- `y` : (int)   

- `sens` : (int)   


#### Retour

- (int)


#### Description

Regarde si le poulet peut aller à la position x,y
-> si oui, renvoit la nouvelle coordonnée x ou y

## afficher_bande_de_couleur

```c
void afficher_bande_de_couleur(void);
```
#### Paramètres

- (void)  

#### Retour

- (void)  

#### Description

Gère les commandes entrées, fonction principale du jeu

## menu

```c
void menu(void);
```
#### Paramètres

- (void)  

#### Retour

- (void)  

#### Description

Affiche menu principal

## main

```c
int main(void);
```
#### Paramètres

- (void)  

#### Retour

- (int)  

#### Description

Fonction main
