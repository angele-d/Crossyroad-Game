# Documentation – Fichier `poulet.c`

## Sommaire
- [createPoulet](#createpoulet)
- [destroyPoulet](#destroypoulet)
- [check_if_is_dead](#check_if_is_dead)
- [update_pos_poulet](#update_pos_poulet)
- [kill_poulet](#kill_poulet)
- [move_left](#move_left)
- [move_right](#move_right)
- [move_up](#move_up)
- [move_down](#move_down)

---

## createPoulet

```c
Poulet * createPoulet(Lane* lane);
```
#### Paramètres

- `lane` : (Lane*)  
Lane où sera le poulet

#### Retour

- (Poulet*)  

#### Description

Créer un poulet, initialise sa position,tile, et son état (mort ou vivant)


## destroyPoulet

```c
void destroyPoulet(Poulet* p);
```
#### Paramètres

- `p` : (Poulet*)

#### Retour

- (void)  

#### Description

Libère Poulet

## check_if_is_dead

```c
void check_if_is_dead(Poulet* poulet);
```
#### Paramètres

- `poulet` : (Poulet*)  


#### Retour

- (void)  

#### Description

Vérifie si le poulet est mort

## update_pos_Poulet

```c
void update_pos_Poulet(Poulet* poulet, int time);
```
#### Paramètres

- `poulet` : (Poulet*)  

- `time` : (int)  

#### Retour

- (void)  
 

#### Description

Met à jour la position du poulet de time, ie, il glisse si il est sur des rondins

## kill_Poulet

```c
void kill_Poulet(Poulet* poulet);
```

#### Paramètres

- `poulet` : (Poulet*)  


#### Retour

- (void)

#### Description

Tue le poulet

## move_left

```c
bool move_left(Poulet* poulet);
```
#### Paramètres

- `poulet` : (Poulet*)  

#### Retour

- (bool)  

#### Description

Bouge le poulet à gauche si possible et renvoie vrai si oui

## move_right

```c
bool move_right(Poulet* poulet);
```
#### Paramètres

- `poulet` : (Poulet*)  

#### Retour

- (bool)  

#### Description

Bouge le poulet à droite si possible et renvoie vrai si oui

## move_up

```c
bool move_up(Poulet* poulet, Lane* lane_up);
```
#### Paramètres

- `poulet` : (Poulet*) 

- `lane_up` : (Lane*) 

#### Retour

- (bool)  

#### Description

Bouge le poulet en haut si possible et renvoie vrai si oui


## move_down

```c
bool move_down(Poulet* poulet, Lane* lane_down);
```
#### Paramètres

- `poulet` : (Poulet*) 

- `lane_down` : (Lane*) 

#### Retour

- (bool)  

#### Description

Bouge le poulet en bas si possible et renvoie vrai si oui
