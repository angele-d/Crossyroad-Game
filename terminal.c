
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Codes ANSI pour les couleurs de fond
#define GREEN  "\033[42m"
#define WHITE "\033[47m"
#define BLUE   "\033[44m"
#define BLACK "\033[40m"
#define RESET  "\033[0m"
#define CLEAR "\033[H\033[J"

int fond(void){
    int nbr = rand()%4;
    return nbr;
}

int fond_defil(int *liste,const char** couleurs,int y) {
    int nbr = fond();
    for (int i = 9; i > 0; i--) { 
        liste[i] = liste[i-1];
    }
    liste[0] = nbr;
    for (int i = 0; i < 15; i++) { 
        // Afficher une bande de couleur
        printw("%s                     \n", couleurs[liste[i]]);  // Choisir une couleur à partir du tableau
    }
    printw("%s", RESET);
    return y+1;
}

void deplacement(int x, int y,const char** couleurs,int *liste){
    for(int i=0;i<15;i++){
        if (i==y){
            for(int u=0;u<x;u++){
                printw("%s ", couleurs[liste[i]]);
            }
            printw("%s☺", couleurs[liste[i]]);
            for(int u=x+1;u<15;u++){
                printw("%s ", couleurs[liste[i]]);
            }
        }
        else{
            printw("%s                     \n", couleurs[liste[i]]);
        }
    }
}

void afficher_bande_de_couleur(void) {
    const char* couleurs[] = {GREEN, WHITE, BLUE, BLACK};
    int x = 11;
    int y = 14;
    printw(CLEAR);
    int *ligne = malloc(sizeof(int)*15);
    // Initialise l'écran
    int num_couleurs = fond();
    ligne[14] = num_couleurs;
    printw("%s          ☺          \n", couleurs[num_couleurs]);
    for (int i = 0; i < 14; i++) {
        int num_couleurs = fond();
        ligne[i] = num_couleurs;
        // Afficher une bande de couleur
        printw("%s                     \n", couleurs[num_couleurs]);  // Choisir une couleur à partir du table
    }
    printw("%s", RESET);
    int ch;
    int passe = 0;
    while ((ch = getch()) != 'q') {  // Continuer jusqu'à ce que l'utilisateur appuie sur 'q'
        if(passe==1){
            passe = 0;
            y = fond_defil(ligne,couleurs,y);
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
        deplacement(x, y, couleurs, ligne);
        refresh();
    }
    free(ligne);
    }

int main(void) {
    srand(time(NULL));
    initscr();
    start_color();
    // Désactive le traitement normal des caractères(touche "Entrée")
    raw();
    // Active les flèches
    keypad(stdscr, TRUE);
    afficher_bande_de_couleur();
    endwin();
    return 0;
}
