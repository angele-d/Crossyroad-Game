# Instructions pour lancer notre jeu


## Lancement du jeu en terminal

### Pré-installation et lancement

Pré-installation:

```bash
sudo apt update
sudo apt install libncurses5-dev libncursesw5-dev
```

Lancement: 

```bash
make terminal run_terminal
```

N'hésitez pas à étendre l'interface de votre terminal !

### Menu

- 1: Jouer 
- 2: Quitter 

NB: N'importe quelle touche autre que '2' vous permet de jouer 

### Dans le jeu

+ Flèches directionnelles pour se déplacer
+ Touche _Space_ pour rester sur place

Légende des différentes lanes:
- Vert: Prairie
- Bleu: Rivière (Lylipad / Rondins)
- Blanc: Train
- Noir: Route

## Lancement du jeu en SDL

### Pré-Installation et lancement

Pré-Installation: 

```bash
sudo apt update
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev
```

Lancement:

```bash
make jeu run_jeu
```

N'hésitez pas à cliquer sur les boutons du menu pour explorer toutes les possibilités du jeu !
