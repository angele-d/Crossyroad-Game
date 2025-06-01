# Crossy Road

Ce deuxième PPII (effectué en groupe de 4) est l'occasion pour nous d'améliorer nos compétences en C, et notre maîtrise des structures de données.

## Objectifs :

* Recréer le jeu de Crossy Road en C.
* Avoir un jeu intéressant à regarder, fluide et original.
* Avoir un jeu fonctionnel pour fin mai.

## Fonctionnalités :

* Le jeu devra permettre de jouer avec une ou plusieurs IA. **Obligatoire**
* Le jeu possède une interface terminal et une interface SDL. **Obligatoire**
* Le jeu possède des designs originaux agréables à regarder. **Important**
* La partie SDL du jeu doit avoir différents visuels possibles, qui n'influencent pas le gameplay.
* Le joueur peut utiliser ses pièces pour acheter des IAs avec lesquels il pourra jouer.
* Le jeu doit permettre au joueur de sauvegarder sa progression en local. **Important**

## Architecture :

* Le jeu est codé en C.
* L'interface graphique utilisera la librairie SDL2.
* Des librairies connexes à SDL2 pourront être utilisées.
* Des librairies telles que ncurses seront utilisées pour le mode terminal.

## Contraintes :

* Le jeu doit être fluide.
* Le jeu ne doit pas présenter de fuite de mémoire ou de crash.
* Le code du jeu doit être accompagné de tests.

## Critères de validation :

* Le jeu compile sans erreur sur une distribution Linux.
* Le jeu est jouable depuis le terminal et via l’interface SDL2.
* Le gameplay est fluide, sans ralentissements visibles.
* Aucune fuite mémoire n’est détectée par le sanitizer.
* L’IA peut traverser plusieurs lignes de terrain sans mourir immédiatement.
* Le joueur peut sauvegarder une partie et la recharger.
* La vue isométrique est intégrée et utilisable dans SDL.

## Livrables :

* Le jeu doit être fini pour fin mai.
* Une présentation du jeu sera faite début juin.
* La présentation en vue isométrique doit être finie pour avril.
