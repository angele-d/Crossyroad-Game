# Documentation – Fichier `IA.c`

## Sommaire
- [droit](#droit)
- [max](#max)
- [val](#val)
- [phase3](#phase3)
- [IA_1](#ia_1)
- [IA_2](#ia_2)
- [IA_3](#ia_3)
- [IA_4](#ia_4)
- [IA_5](#ia_5)
- [IA_6](#ia_6)
- [IA_7](#ia_7)
- [IA_8](#ia_8)
- [update_IA](#update_ia)


---

## droit

```c
int droit(Map* map, int x, int y);
```
#### Paramètres

- `map` : (Map*)  
Valeur x

- `x` : (int)  
Valeur x

- `y` : (int)  
Valeur y

#### Retour

- (int)  
2 ou -2 selon les droits

#### Description



## max

```c
int max(int a, int b);
```
#### Paramètres

- `a` : (int)  

- `b` : (int)  

#### Retour

- (int)  
Maximum entre a et b

#### Description

Calcul du maximum entre 2 int

## val

```c
int val(int a, int a2, int b2, int c2, int d2);
```
#### Paramètres

- `a` : (int)  

- `a2` : (int) 

- `b2` : (int)  

- `c2` : (int) 

- `d2` : (int)  


#### Retour

- (int)  


#### Description



## phase3

```c
int phase3(Map* map, int x , int y, int a);
```
#### Paramètres

- `map` : (Map*)  

- `x` : (int) 

- `y` : (int)  

- `a` : (int) 


#### Retour

- (int)  


#### Description


## IA_1

```c
int* IA_1(Map* map,int xPoulet, int yPoulet);
```
#### Paramètres

- `map` : (Map*)  

- `xPoulet` : (int) 

- `yPoulet` : (int)  


#### Retour

- (int*)  
Tableau de taille 2 des nouvelles coords x et y du poulet


#### Description

Poulet peu intelligent qui veut juste aller tout droit (et qui se bloque si arbre devant)

## IA_2

```c
int* IA_2(Map* map,int xPoulet, int yPoulet);
```
#### Paramètres

- `map` : (Map*)  

- `xPoulet` : (int) 

- `yPoulet` : (int)  


#### Retour

- (int*)  
Tableau de taille 2 des nouvelles coords x et y du poulet


#### Description

Poulet qui va tout droit et va vers le centre si il y a un obstacle devant

## IA_3

```c
int* IA_3(Map* map,int xPoulet, int yPoulet);
```
#### Paramètres

- `map` : (Map*)  

- `xPoulet` : (int) 

- `yPoulet` : (int)  


#### Retour

- (int*)  
Tableau de taille 2 des nouvelles coords x et y du poulet


#### Description

Poulet qui avance s'il n'y a pas de voitures ou de train et s'il y a un rondin

## IA_4

```c
int* IA_4(Map* map,int xPoulet, int yPoulet);
```
#### Paramètres

- `map` : (Map*)  

- `xPoulet` : (int) 

- `yPoulet` : (int)  


#### Retour

- (int*)  
Tableau de taille 2 des nouvelles coords x et y du poulet


#### Description

Poulet avance si il n'y a pas de voitures ou de train et s'il y a un rondin et se dirige vers nénuphar et contourne arbre

## IA_5

```c
int* IA_5(Map* map,int xPoulet, int yPoulet);
```
#### Paramètres

- `map` : (Map*)  

- `xPoulet` : (int) 

- `yPoulet` : (int)  


#### Retour

- (int*)  
Tableau de taille 2 des nouvelles coords x et y du poulet


#### Description

Poulet avance si il n'y a pas de voitures ou de train et s il y a un rondin et se dirige vers chemin nénuphar et contourne arbre

## IA_6

```c
int* IA_6(Map* map,int xPoulet, int yPoulet);
```
#### Paramètres

- `map` : (Map*)  

- `xPoulet` : (int) 

- `yPoulet` : (int)  


#### Retour

- (int*)  
Tableau de taille 2 des nouvelles coords x et y du poulet


#### Description

Poulet avance avec l'algorithme Min/Max de profondeur 3

## IA_7

```c
int* IA_7(Map* map,int xPoulet, int yPoulet);
```
#### Paramètres

- `map` : (Map*)  

- `xPoulet` : (int) 

- `yPoulet` : (int)  


#### Retour

- (int*)  
Tableau de taille 2 des nouvelles coords x et y du poulet


#### Description

Poulet avance après avoir simulé la suite pour attendre le meilleur moment avant de se lancer

## IA_8

```c
int* IA_2(Map* map,int xPoulet, int yPoulet);
```
#### Paramètres

- `map` : (Map*)  

- `xPoulet` : (int) 

- `yPoulet` : (int)  


#### Retour

- (int*)  
Tableau de taille 2 des nouvelles coords x et y du poulet


#### Description

Poulet avance avec l'algorithme de Dijkstra

## update_IA

```c
void update_IA(Poulet** liste_poulet, int* liste_IA, int len, Map* map);
```
#### Paramètres

- `liste_poulet` : (Poulet*)  

- `liste_IA` : (int*) 
Liste des poulets IA présents dans le jeu

- `len` : (int)  

- `map` : (Map*)  

#### Retour

- (void)  


#### Description

Met à jour chacun des poulets de la liste, en utilisant l'IA de liste_IA, correspondant (de longueur len), et la Map map








