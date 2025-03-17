#include <unistd.h>
#include <termios.h>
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
    srand(time(NULL));
    int nbr = rand()%4;
    return nbr;
}

void fond_defil(int *liste,const char** couleurs) {
    int nbr = fond();
    for (int i = 9; i > 0; i--) { 
        liste[i] = liste[i-1];
    }
    liste[0] = nbr;
    for (int i = 0; i < 10; i++) { 
        // Afficher une bande de couleur
        printf("%s         ☺                \n", couleurs[liste[i]]);  // Choisir une couleur à partir du tableau
    }
    printf("%s", RESET);
}

void afficher_bande_de_couleur(void) {
    const char* couleurs[] = {GREEN, WHITE, BLUE, BLACK};
    printf(CLEAR);
    int *ligne = malloc(sizeof(int)*20);
    // Initialise l'écran
    for (int i = 0; i < 10; i++) {  // 100 itérations pour défiler
        int num_couleurs = fond();
        ligne[i] = num_couleurs;
        // Afficher une bande de couleur
        printf("%s                         \n", couleurs[num_couleurs]);  // Choisir une couleur à partir du table
    }
    printf("%s", RESET);
    for (int i = 0; i < 50; i++) {
        sleep(1);
        printf(CLEAR);
        fond_defil(ligne,couleurs);
        // Attendre un peu avant de passer à la prochaine bande
    }
    free(ligne);
}

int main(void) {
    afficher_bande_de_couleur();
    return 0;
}

/*
int main(int argc, char *argv[]){
    tcgetattr(STDIN_FILENO, &term) : Lit les paramètres actuels du terminal.
    tcsetattr(STDIN_FILENO, TCSANOW, &term) : Applique les paramètres modifiés.
    char buf = 0;
    read(STDIN_FILENO, &buf, 1); // Lit un caractère
    term.c_lflag |= ECHO; // Activer l'écho pour retranscrire ce que je fais (affiche)
    term.c_lflag &= ~ECHO; // Désactiver l'écho
    if (touche[0] == '\033' && touche[1] == '[') {
        // Détecter la direction de la flèche
        switch (touche[2]) {
            case 'A':
                printf("Flèche haut\n");
                break;
            case 'B':
                printf("Flèche bas\n");
                break;
            case 'C':
                printf("Flèche droite\n");
                break;
            case 'D':
                printf("Flèche gauche\n");
                break;
            default:
                printf("Autre touche\n");
                break;
        }
}
*/
