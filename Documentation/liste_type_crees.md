# Documentation – Ensemble des types du jeu


- [Map](#map)
- [Lane](#lane)
- [Poulet](#poulet)
- [RectInfo](#rectinfo)
- [TabVisu](#tabvisu)


## Map

- Lane* `lane`;  
- struct map* `next`;

## Lane

- char `type`;   
p = prairie, t = train, l = riviere (lylipad), r = route, b = rondins (bois)  
- bool `direction`;   
true = gauche->droite ; false = droite->gauche //Pas direction = true  
- int `speed`;   
Vitesse obstacle  
- int `spacing`;   
Espace entre chaque obstacle  
- int `lenObstacle`;   
longueur de l'obstacle  
- float* `coords`;  
Coordonnées de la lane
- bool* `coin`;  
Coin dans la lane
- bool* `obstacle`;  
Obstacles dans la lane  
- int `timer`;  

## Poulet


- Lane * `lane`;   
Désigne la lane où se situe le poulet
- int `y`;
- int `offset`;
- int `orientation`;
- int `tile`;   
Tile du poulet comprise entre 3 et 11
- float `pos`;   
Coordonnée x du poulet comprise entre 30 et 110
- int `time_went_back`;   
Compte le nombre de fois où le poulet est allé en arrière pour le tuer s'il va trop loin
- bool `alive`;   
Vérifie si le poulet est en vie


## RectInfo

- SDL_Rect `rect`;  
Rect créé
- SDL_Rect `sprite`;  
Sprite associée
- SDL_Texture* `texture`;  
Texture associée

## TabVisu

- int* `tab`;

- struct tabVisu* `next`;
