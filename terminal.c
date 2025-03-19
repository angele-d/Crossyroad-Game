
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int fond(void){
    int nbr = rand()%4;
    return nbr;
}

int fond_defil(int *liste,int y) {
    int nbr = fond();
    for (int i = 9; i > 0; i--) { 
        liste[i] = liste[i-1];
    }
    liste[0] = nbr;
    for (int i = 0; i < 15; i++) { 
        attron(COLOR_PAIR(liste[i]));
        mvprintw(i, 0, "                     \n");  // Choisir une couleur à partir du table
        attroff(COLOR_PAIR(liste[i]));
    }
    //refresh();
    return y+1;
}

void deplacement(int x, int y,int *liste){
    for(int i=0;i<15;i++){
        if (i==y){
            for(int u=0;u<x;u++){
                attron(COLOR_PAIR(liste[i]+1));
                mvprintw(i, 0, " \n");  // Choisir une couleur à partir du table
                attroff(COLOR_PAIR(liste[i]));
            }
            attron(COLOR_PAIR(liste[i]+1));
            mvprintw(i, 0, "x\n");  // Choisir une couleur à partir du table
            attroff(COLOR_PAIR(liste[i]));
            for(int u=x+1;u<15;u++){
                attron(COLOR_PAIR(liste[i]+1));
                mvprintw(i, 0, " \n");  // Choisir une couleur à partir du table
                attroff(COLOR_PAIR(liste[i]));
            }
        }
        else{
            attron(COLOR_PAIR(liste[i]));
            mvprintw(i, 0, "                     \n");  // Choisir une couleur à partir du table
            attroff(COLOR_PAIR(liste[i]));
        }
    }
}

void afficher_bande_de_couleur(void) {
    int x = 11;
    int y = 14;
    clear();
    int *ligne = malloc(sizeof(int)*15);
    // Initialise l'écran
    int num_couleurs = fond();
    ligne[14] = num_couleurs;
    attron(COLOR_PAIR(num_couleurs+1));
    mvprintw(14, 0, "          x          \n");
    attroff(COLOR_PAIR(num_couleurs+1));
    for (int i = 0; i < 14; i++) {
        int num_couleurs = fond();
        ligne[i] = num_couleurs;
        // Afficher une bande de couleur
        attron(COLOR_PAIR(num_couleurs+1));
        mvprintw(i, 0, "                     \n");  // Choisir une couleur à partir du table
        attroff(COLOR_PAIR(num_couleurs+1));
    }
    clear();
    int ch;
    int passe = 0;
    while ((ch = getch()) != 'q') {  // Continuer jusqu'à ce que l'utilisateur appuie sur 'q'
        if(passe==1){
            passe = 0;
            y = fond_defil(ligne,y);
        }
        else{
            passe += 1;
        }
        switch (ch) {
            case KEY_UP:
                // Flèche haut
                y += 1;
                break;
            case KEY_DOWN:
                // Flèche bas
                y -= 1;
                break;
            case KEY_LEFT:
                // Flèche gauche
                x -= 1;
                break;
            case KEY_RIGHT:
                // Flèche droite
                x += 1;
                break;
            default:
                break;
        }
        deplacement(x, y, ligne);
        refresh();
    }
    free(ligne);
    }

int main(void) {
    srand(time(NULL));  // Initialisation du générateur de nombres aléatoires
    initscr();  // Initialisation de l'écran
    start_color();  // Activation des couleurs

    init_pair(1, COLOR_WHITE, COLOR_GREEN);  // Définition de la paire de couleurs
    init_pair(2, COLOR_WHITE, COLOR_BLUE);
    init_pair(3, COLOR_BLACK, COLOR_WHITE);
    init_pair(4, COLOR_WHITE, COLOR_BLACK);

    raw();
    keypad(stdscr, TRUE);
    afficher_bande_de_couleur();
    endwin();  // Termine la session ncurses et restaure l'état du terminal
    return 0;
}
