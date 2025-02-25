## Prérequis :

D'après l'analyse du jeu de Crossy Road, le joueur peut se déplacer horizontalement sur 9 cases, et peut voir un total de 15 cases, il peut se déplacer infiniment vers le haut, mais ne peut retourner que 4 cases en arrière et voir que 15 cases en avant.

> Il faut donc que la structure de donnée choisie permette l'affichage d'une matrice 15\*25.

Dans le jeu crossy Road on distingue deux types d'objet : 
- Les obstacles statiques (par exemples, les arbres), ou les pièces.
- Les obstacles mouvant, tels que, les trains, les vehicules, et les rondins.

> Il faut donc que la structure de donnée choisie permette à la fois de générer des obstacles mouvants, mais aussi de stocker des objets statiques.

Dans le jeu Crossy Road, le terrain est généré procéduralement, et la difficulté des obstacles augmente avec le score.

> Il faut donc une structure modifiable au cours de la partie pour modifier le terrain, et la génération en elle même doit être influençable.
## Structure générale (génération):
### La map 

```c
typedef struct map{
Lane* lane;
struct map* next;
} Map;
```
La map, c'est la structure la plus haute, du moins dans la logique de base du jeu. Celle-ci fonctionne comme une liste (on a accès au premier élément).

### La lane

```c
typedef struct lane{
char type;
bool direction;
float speed;
float spacing;
Coords* c;
bool* coin;
bool* obstacle;
} Lane;
```
- Le charactere type dicte le type de ligne auquel on a affaire, (camion, voiture, radeau, train, fôret, rivière).
- Les 3 information direction, speed et frequency permettent de donner plus d'information sur la nature des obstacles mouvant (camion, voiture, radeau) (*pour les trains, la vitesse correspondra au temps d'attente entre le signal et le passage du train*)
- Le tableau coin et obstacle sont là pour stocker l'emplacement de ces derniers sur la lane.  (*Obstacle correspondra aux emplacement des arbres pour les lanes de types fôret, et au lylipads pour la rivière*)
- La lane stocke toute les information d'une ligne horizontale, c'est un chainon de la liste double, et en temps que chainon, ce dernier stocke l'adresse du chainon suivant. 

> Ainsi la **map** permet de cartographier les caractéristiques des lanes accessibles aux joueurs.

#### Constructeurs :
```c
bool emptyMap(Map* map) ; //Verifier qu'une map est vide
bool emptyLane(Lane* lane) ; //Verifier qu'une lane est vide
 
Lane* createLane(char type, bool direction, float speed, float spacing, bool* coin, bool* obstacle); //Définit une lane selon les paramètres choisis. Seul le paramètre c sera à attribuer individuellement
void removeLane(Lane* lane); //Libère la mémoire

Map* createMap(); //Creer une structure Map initialisée à NULL pour tous ses paramètres
void removeMap(Map* map); //Libère la mémoire

Map* addLaneToMap(Map* map, Lane* lane); // Rajoute une nouvelle lane au plus haut de la map
void removeLaneFromMap(Map* map); // supprime la lane au plus bas de la map

```

## Structure générale (jeu):
### Les coords
Il nous faut maintenant une structure permettant de calculer les positions des véhicules et des rondins.
Je pense qu'un tableau fera l'affaire
```c 
typedef struct{
int[10] tab;
} coords;
```
- Ce qu'il nous est important, c'est d'initialisé ces coordonnées, en effet dans le jeu, les voitures/rondins sont déjà en train de se mouvoir lorsqu'elle apparaisse à l'écran.
	ll faut donc avoir dans les tableau les coordonnées de l'avant de chacune des voiture.
- Il nous faut ensuite une fonction pour mettre a jour ces coordonnées qui prend en compte le delta timing. et qui supprime les valeurs trop grande.
- Dernièrement il faut être capable de supprimer le tableau.
```c
Coords* createCoords(); //Creer une structure Coords initialisée avec des -1. dans le tableau
void removeCoords(Coords* c); //Libère la mémoire

/*En dessous: Pas encore modif/fait */
coords newcoords(lane l);
void updatecoords(coords c,float delta);
void supprimevoiture(coords c,int posvoiture); //supprime la voiture la plus proche de posvoiture (outil de debug pour l'instant)
void supprimecoords(coords c);
```
> Cette structure nous permettra de gérer la position des voitures en temps réel. 
## Environnement du jeu:
Nous avons maintenant définit les types nécessaires à la création du jeu. Il nous faut maintenant définir la grille de jeu sur laquelle le joueur évoluera.

Pour moi une matrice de char est le plus indiqué:

```
// Exemple d'une matrice
==G=====H==G=====H======GGGGGGGG000H0H00R00#
==G=====H==G====HH======GGBGGGGG000H0H00000=
==G========G==H=H=======GGGGGGBG0H0H0000000=
##-###-C###-###CC#######B-----B-OROOOOOOOOO#
##-###BC#C#-###C########----B---OROOOROOROO#
##-###-C#C#-#####C######----B--BOOLOLROOROO#
##-###-#C##-##C##C######B------BOOOROOOOOOO#
##-###-#C##-############--------LOOROOOOOOO#
##B###-#C##-###CC#######--B-----OOOROOOOOOO#
##-###-##C#-###CC#######------B-OROROOOOROO#
==G======H=G==H=H=======GGGGGBGG0H000000H00=
==G========G============BGGGBGGG0H000000000=
==G========G============BGGGGGGG00000000000=
```