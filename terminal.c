#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "lanes.h"

#define LANELENG 21

// Génère un nombre aléatoire de 0 à 3
Lane *genereLane(void){
    int nbr = rand()%5;
    Lane* lane;
    bool* coin = malloc((sizeof(bool))*LANELENG);
    bool* obstacle = malloc(sizeof(bool)*LANELENG);
    for(int i=0;i<21;i++){
        coin[i]=false;
        obstacle[i]=false;
    }
    if(nbr==0){
        lane = createLane('p', true, 0, 0, 0, coin, obstacle);
    }
    else if(nbr==1){
        lane = createLane('l', true, 0, 0, 0, coin, obstacle);
    }
    else if(nbr==2){
        lane = createLane('t', true, 0, 0, 0, coin, obstacle);
    }
    else if(nbr==3){
        lane = createLane('r', true, 0, 0, 0, coin, obstacle);
    }
    else {
        lane = createLane('b', true, 0, 0, 0, coin, obstacle);
    }
    return lane;
}

void obstacle(Map*map, int score){
    Lane *lane = genereLane();
    switch (lane -> type) {
        case 'p': // Prairie
            lane = generePrairie(map,score);
            break;
        case 'l': // Lilypad
            lane = genereRivière(map,score);
            break;
        case 't': // Train
            lane = genereTrain();
            break;
        case 'r': // Voiture
            break;
        case 'b': // Rondins
            break;
    }
}

int couleur(Lane *lane){
    switch (lane -> type) {
        case 'p': // Prairie
            return 1;
        case 'l': // Lilypad
            return 2;
        case 't': // Train
            return 3;
        case 'r': // Voiture
            return 4;
        case 'b': // Rondins
            return 5;
        default:
            return 1;
    }
}

// Applique les entrées des flèches sur l'affichage
void deplacement(int x, int y,Map *map){
    for(int i=0;i<15;i++){
        // Si le poulet est sur cette ligne
        if (i==y){
            for(int u = 0; u < 21; u++){
                // Active la couleur liste[i]+1
                attron(COLOR_PAIR(couleur(map -> lane)));
                if(u == x){
                    mvprintw(i, u, "x");
                } else {
                    mvprintw(i, u, " ");
                }
                attroff(COLOR_PAIR(couleur(map -> lane)));
            }
        }
        else{
            attron(COLOR_PAIR(couleur(map -> lane)));
            mvprintw(i, 0, "                     ");
            attroff(COLOR_PAIR(couleur(map -> lane)));
        }
        map = map -> next;
    }
}

// Fait défiler le fond de couleur toutes les 2 commandes tapées
int fond_defil(Map *map,int y, int x) {
    Lane *lane = genereLane();
    map = addLaneToMap(map, lane);
    removeLaneFromMap(map);
    // Fait défiler avec la nouvelle liste
    deplacement(x,y+1, map);
    return y+1;
}


Map *debut(void){
    Map *map = createMap();
    bool* coin = malloc((sizeof(bool))*LANELENG);
    bool* obstacle = malloc(sizeof(bool)*LANELENG);
    for(int i=0;i<21;i++){
        coin[i]=false;
        obstacle[i]=false;
    }
    Lane *deb = createLane('p', true, 0, 0, 0, coin, obstacle);
    for(int i=0;i<15;i++){
        map = addLaneToMap(map, deb);
    }
    return map;
}

// Fonction principale prenant en compte les commandes entrées
void afficher_bande_de_couleur(void) {
    int score = 0;
    Map* map = debut();
    int x = 10;
    int y = 7;
    // Nettoie l'écran
    clear();

    for (int i = 0; i < 15; i++) {
        attron(COLOR_PAIR(couleur(map -> lane)));
        if(i == 7){
            mvprintw(i, 0, "          x          ");
        }
        else{
            mvprintw(i, 0, "                     ");
        }
        attroff(COLOR_PAIR(couleur(map -> lane)));
    }
    refresh();
    int ch;
    int passe = 0;
    // Continue jusqu'à ce que l'utilisateur appuie sur 'q'
    while ((ch = getch()) != 'q') {
        if(x < 0 || x > 20 || y < 0 || y > 14){
            break;
        }
        // Fait défiler une fois sur deux
        if(passe==1){
            passe = 0;
            y = fond_defil(map,y,x);
        }
        else{
            passe += 1;
        }
        // Regarde les commandes entrées
        switch (ch) {
            case KEY_UP:
                y -= 1;
                break;
            case KEY_DOWN:
                y += 1;
                break;
            case KEY_LEFT:
                x -= 1;
                break;
            case KEY_RIGHT:
                x += 1;
                break;
            default:
                break;
        }
        deplacement(x, y, map);
        refresh();
    }
    if(x < 0 || x > 20 || y < 0 || y > 14){
        mvprintw(10, 10, "Tu es sorti de l'écran, tu as perdu !");
    }
    removeMap(map);
    }

int main(void) {
    srand(time(NULL));
    // Initialise l'écran
    initscr();
    // Active les couleurs
    start_color();
    // Définition des couleurs
    init_pair(1, COLOR_WHITE, COLOR_GREEN);// Prairie
    init_pair(2, COLOR_GREEN, COLOR_BLUE);// Lilypad
    init_pair(3, COLOR_BLACK, COLOR_WHITE);// Train
    init_pair(4, COLOR_WHITE, COLOR_BLACK);// Voiture
    init_pair(5, COLOR_WHITE, COLOR_BLUE);// Rondins

    // Désactive le traitement normal des entrées clavier
    raw();
    // Active les flèches
    keypad(stdscr, TRUE);
    afficher_bande_de_couleur();
    // Termine la session ncurses et restaure l'état du terminal
    endwin();
    return 0;
}


/*bande_de_couleur /home/elisagirres/Documents/Crossy road/ppii-s6-grp-1/terminal.c:155
         #5 0x5a484add70a4 in main /home/elisagirres/Documents/Crossy road/ppii-s6-grp-1/terminal.c:203
                           #6 0x7afffa82a1c9 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:58
                                    #7 0x7afffa82a28a in __libc_start_main_impl ../csu/libc-start.c:360
                           #8 0x5a484add63e4 in _start (/home/elisagirres/Documents/Crossy road/ppii-s6-grp-1/terminal+0x23e4) (BuildId: eed69341c49cf7ee8635c697f4765697e5db0d0d)

                  AddressSanitizer can not provide additional info.
                                                                   SUMMARY: AddressSanitizer: SEGV /home/elisagirres/Documents/Crossy road/ppii-s6-grp-1/structures.c:7 in emptyMap
                   ==6700==ABORTING
                                   make: *** [Makefile:32 : run_terminal] Erreur 1
*/