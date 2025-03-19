#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Génère un nombre aléatoire de 0 à 3
int fond(void){
    int nbr = rand()%4;
    return nbr;
}

// Applique les entrées des flèches sur l'affichage
void deplacement(int x, int y,int *liste){
    for(int i=0;i<15;i++){
        // Si le poulet est sur cette ligne
        if (i==y){
            for(int u = 0; u < 21; u++){
                // Active la couleur liste[i]+1
                attron(COLOR_PAIR(liste[i] + 1));
                if(u == x){
                    mvprintw(i, u, "x");
                } else {
                    mvprintw(i, u, " ");
                }
                attroff(COLOR_PAIR(liste[i] + 1));
            }
        }
        else{
            attron(COLOR_PAIR(liste[i]+1));
            mvprintw(i, 0, "                     ");
            attroff(COLOR_PAIR(liste[i]+1));
        }
    }
}

// Fait défiler le fond de couleur toutes les 2 commandes tapées
int fond_defil(int *liste,int y, int x) {
    int nbr = fond();
    // Met à jour la liste pour faire défiler le fond
    for (int i = 14; i > 0; i--) { 
        liste[i] = liste[i-1];
    }
    liste[0] = nbr;
    // Fait défiler avec la nouvelle liste
    deplacement(x,y+1, liste);
    return y+1;
}

// Fonction principale prenant en compte les commandes entrées
void afficher_bande_de_couleur(void) {
    int x = 10;
    int y = 7;
    // Nettoie l'écran
    clear();
    int *ligne = malloc(sizeof(int)*15);
    for (int i = 0; i < 15; i++) {
        int num_couleurs = fond();
        ligne[i] = num_couleurs;
        attron(COLOR_PAIR(num_couleurs+1));
        if(i == 7){
            mvprintw(i, 0, "          x          ");
        }
        else{
            mvprintw(i, 0, "                     ");
        }
        attroff(COLOR_PAIR(num_couleurs+1));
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
            y = fond_defil(ligne,y,x);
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
        deplacement(x, y, ligne);
        refresh();
    }
    if(x < 0 || x > 20 || y < 0 || y > 14){
        mvprintw(10, 10, "Tu es sorti de l'écran, tu as perdu !");
    }
    free(ligne);
    }

int main(void) {
    srand(time(NULL));
    // Initialise l'écran
    initscr();
    // Active les couleurs
    start_color();
    // Définition des couleurs
    init_pair(1, COLOR_WHITE, COLOR_GREEN);
    init_pair(2, COLOR_WHITE, COLOR_BLUE);
    init_pair(3, COLOR_BLACK, COLOR_WHITE);
    init_pair(4, COLOR_WHITE, COLOR_BLACK);

    // Désactive le traitement normal des entrées clavier
    raw();
    // Active les flèches
    keypad(stdscr, TRUE);
    afficher_bande_de_couleur();
    // Termine la session ncurses et restaure l'état du terminal
    endwin();
    return 0;
}
