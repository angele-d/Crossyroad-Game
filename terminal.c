#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include "lanes.h"

// Affiche les coins sur le terminal
void coin(Lane* lane, int i){
    for(int x=0;x<VIEWLENGTH;x++){
        if((lane -> coin)[x]){
            // Il n'y a pas de coin sur une obstacle sauf si c'est un lilypad 
            // Il n'y a pas de coin sur un rondin
            if(!lane -> obstacle[x] || (lane -> type == 'l' && lane -> obstacle[x])){
                switch (lane -> type) {
                    case 'p': // Prairie
                        if((lane -> coin)[x]){
                            attron(COLOR_PAIR(11));
                            mvprintw(i, x, "0");
                            attroff(COLOR_PAIR(11));
                        }
                        break;
                    case 'l': // Lilypad
                        if((lane -> coin)[x]){
                            attron(COLOR_PAIR(12));
                            mvprintw(i, x, "0");
                            attroff(COLOR_PAIR(12));
                        }
                        break;
                    case 't': // Train
                        if((lane -> coin)[x]){
                            if((lane->coords)[0] >= 0. && lane -> timer <= 1500){
                                attron(COLOR_PAIR(18));
                                mvprintw(i, x, "0");
                                attroff(COLOR_PAIR(18));
                            }
                            else{
                                attron(COLOR_PAIR(13));
                                mvprintw(i, x, "0");
                                attroff(COLOR_PAIR(13));
                            }
                        }
                        break;
                    case 'r': // Voiture
                        if((lane -> coin)[x]){
                            attron(COLOR_PAIR(14));
                            mvprintw(i, x, "0");
                            attroff(COLOR_PAIR(14));
                        }
                        break;
                    case 'b': // Rondins
                        if((lane -> coin)[x]){
                            attron(COLOR_PAIR(15));
                            mvprintw(i, x, "0");
                            attroff(COLOR_PAIR(15));
                        }
                        break;
                    default:
                        break;
                }
            }
        }
    }
}

// Augmente le nombre de coin si le poulet va sur une case qui contient un coin
int coinObt(Map* map,int x,int y,int coin){
    while(y>0){
        map = map -> next;
        y-=1;
    }
    // Regarde s'il y a un coin sur cette case
    if((map -> lane -> coin)[x]){
        // Le coin est gagné donc on le retire de la map
        (map -> lane -> coin)[x] = false;
        return coin+1;
    }
    else{
        return coin;
    }
}

// Regarde si le poulet est mort
bool mort(Map* map,int x,int y){
    while(y>0){
        map = map -> next;
        y-=1;
    }
    // Le poulet est mort si il est sur une case où il y a un train ou une voiture
    if(map -> lane -> type != 'l' && map -> lane -> type != 'b'){
        return map -> lane -> obstacle[x];
    }
    else{
        return !(map -> lane -> obstacle[x]);
    }
}

// Affiche les obstacles
void obstaType(int i,Lane *lane){
    for(int x=0;x<VIEWLENGTH;x++){
        switch (lane -> type){
            case 'p': // Prairie
                if((lane -> obstacle)[x]){
                    attron(COLOR_PAIR(1));
                    mvprintw(i, x, "^");
                    attroff(COLOR_PAIR(1));
                }
                break;
            case 'l': // Lilypad
                if((lane -> obstacle)[x]){
                    attron(COLOR_PAIR(2));
                    mvprintw(i, x, "o");
                    attroff(COLOR_PAIR(2));
                }
                break;
            case 't': // Train
                if((lane -> obstacle)[x]){
                    attron(COLOR_PAIR(3));
                    mvprintw(i, x, "-");
                    attroff(COLOR_PAIR(3));
                }
                break;
            case 'r': // Voiture
                if((lane -> obstacle)[x]){
                    attron(COLOR_PAIR(4));
                    mvprintw(i, x, "Q");
                    attroff(COLOR_PAIR(4));
                }
                break;
            case 'b': // Rondins
                if((lane -> obstacle)[x]){
                    attron(COLOR_PAIR(5));
                    mvprintw(i, x, "R");
                    attroff(COLOR_PAIR(5));
                }
                break;
            default:
                break;
        }
    }
}



// Fonction pour définir les couleurs de fond
int couleur(Lane *lane){
    switch (lane -> type) {
        case 'p': // Prairie
            return 1;
        case 'l': // Lilypad
            return 2;
        case 't': // Train
            if((lane->coords)[0] >= 0. && lane -> timer <= 1500){
                return 8;
            }
            else{
                return 3;
            }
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
    int i =0;
    while(map->next != NULL){
        attron(COLOR_PAIR(couleur(map -> lane)));
        mvprintw(i, 0, "               ");
        // Affiche les obstacles sur la map
        obstaType(i,map->lane);
        // Affiche les coins sur la map
        coin(map->lane,i);
        // Affiche le poulet
        if(i==y){
            mvprintw(i, x, "x");
        }
        attroff(COLOR_PAIR(couleur(map -> lane)));
        map = map -> next;
        i+=1;
    }
}


// Met à jour les routes et les rondins
void avancement(Map* map){
    // Met à jour les coordonnées des rondins et des voitures
    updateMap(map,1500);
    while(map != NULL){
        if(map -> lane -> type == 'r' || map -> lane -> type == 'b' || map -> lane -> type == 't'){
            // Met à jour le tableau obstacle
            coordsToObstacle(map->lane);
        }
        map = map -> next;
    }
}

// Fait avancer si pas d'obstacle
int droit(Map* map,int x,int y,int sens){
    int i;
    int u;
    // Met à jou  les nouvelles coordonnées selon le sens
    switch(sens){
        case 1:
            i = y-1;
            u = x;
            break;
        case 2:
            i = y+1;
            u = x;
            break;
        case 3:
            i = y;
            u = x-1;
            break;
        case 4:
            i = y;
            u = x+1;
            break;
    }
    while(i>0){
        map = map -> next;
        i-=1;
    }
    // S'il y a un obstacle alors on ne bouge pas
    if((map -> lane -> type == 'p') && (map -> lane -> obstacle[u])){
        switch(sens){
            case 1://-y
                return y;
            case 2://+y
                return y;
            case 3://-x
                return x;
            case 4://+x
                return x;
            default:
                fprintf(stderr,"droit: switch case de if: cas non atteints\n");
                return x;
        }
    }
    // Sinon on se déplace
    else{
        switch(sens){
            case 1://-y
                return y - 1;
            case 2://+y
                return y + 1;
            case 3://-x
                return x - 1;
            case 4://+x
                return x + 1;
            default:
                fprintf(stderr,"droit: switch case de else: cas non atteints\n");
                return x+1;
        }
    }
}

// Fonction principale prenant en compte les commandes entrées
void afficher_bande_de_couleur(void) {
    int score = 0;
    int coin = 0;
    Map *map = startMap();


    int x = 7;
    int y = 12;
    // Nettoie l'écran
    clear();

    // Met à jour les routes et les rondins
    avancement(map);
    // Affiche la map
    deplacement(x, y, map);
    
    refresh();
    int ch;
    int passe = 0;
    bool mortPerso = false;
    // Continue jusqu'à ce que le poulet meurt
    while (!mortPerso) {
        ch = getch();
        // Regarde les commandes entrées
        switch (ch) {
            case KEY_UP:
                if(y<2){
                    break;
                }
                y = droit(map,x,y,1);
                break;
            case KEY_DOWN:
                if(y>13){
                    break;
                }
                y = droit(map,x,y,2);
                break;
            case KEY_LEFT:
                if(x<2){
                    break;
                }
                x = droit(map,x,y,3);
                break;
            case KEY_RIGHT:
                if(x>13){
                    break;
                }
                x = droit(map,x,y,4);
                break;
            default:
                break;
        }
        coin = coinObt(map,x,y,coin);
        // Fait défiler une fois sur trois 
        if(passe==2){
            passe = 0;
            y +=1;
            score += 1;
            map = fond_defil(map,score);
        }
        else{
            passe += 1;
        }
        // Fait avancer le poulet s'il est sur un rondin qui bouge
        Lane* lan = laneY(map,y);
        bool* obs = malloc(VIEWLENGTH * sizeof(bool));
        if(lan -> type == 'b'){
            memcpy(obs, lan->obstacle, VIEWLENGTH * sizeof(bool));
        }
        avancement(map);
        lan = laneY(map,y);
        if(lan -> type == 'b'){
            if (memcmp(obs, lan->obstacle, VIEWLENGTH * sizeof(bool)) != 0){
                if(x < 2){
                    if(obs[1]!=lan->obstacle[1]||obs[2]!=lan->obstacle[2]){
                        if(lan -> direction){
                            x += 1;
                        }
                        else{
                            x -= 1;
                        }
                    }
                }
                else if(x > 13){
                    if(obs[14]!=lan->obstacle[14]||obs[13]!=lan->obstacle[13]){
                        if(lan -> direction){
                            x += 1;
                        }
                        else{
                            x -= 1;
                        }
                    }
                }
                else{
                    if(obs[x+1]!=lan->obstacle[x+1]||obs[x]!=lan->obstacle[x]||obs[x-1]!=lan->obstacle[x-1]){
                        if(lan -> direction){
                            x += 1;
                        }
                        else{
                            x -= 1;
                        }
                    }
                }
                
            }
        }
        free(obs);
        // Regarde si le poulet sort de la map
        if(x < 1 || x > 14 || y > 13 || y < 1){
            break;
        }
        // Vérifie si le poulet est mort
        if(mort(map,x,y)){
            mortPerso = true;
            break;
        }
        // Sinon met à jour l'affichage
        else{
            deplacement(x, y, map);
            refresh();
        }
    }
    // On sort de la boucle
    mvprintw(14, 20, "Vous êtes mort");
    mvprintw(15, 20, "Voici votre score : %d",score);
    mvprintw(16, 20, "Voici vos pièces : %d",coin);
    mvprintw(17, 20, "Appuyer sur 'Echap'");
    removeMap(map);
}

// Affiche le menu principal
void menu(void){
    mvprintw(16, 10, "Que voulez-vous faire ?");
    mvprintw(17, 10, "1 - Jouer");
    mvprintw(18, 10, "2 - Quitter");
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
    init_pair(8, COLOR_BLACK, COLOR_RED);// Train

    init_pair(11, COLOR_YELLOW, COLOR_GREEN);// Prairie
    init_pair(12, COLOR_YELLOW, COLOR_BLUE);// Lilypad
    init_pair(13, COLOR_YELLOW, COLOR_WHITE);// Train
    init_pair(14, COLOR_YELLOW, COLOR_BLACK);// Voiture
    init_pair(15, COLOR_YELLOW, COLOR_BLUE);// Rondins
    init_pair(18, COLOR_YELLOW, COLOR_RED);// Train

    // Désactive le traitement normal des entrées clavier
    raw();
    // Active les flèches
    keypad(stdscr, TRUE);
    int ch;
    menu();
    while (((ch = getch()) != '2')) {
        afficher_bande_de_couleur();
        // Pour revenir au menu principal
        ch = getch();
        clear();
        menu();
    }
    // Termine la session ncurses et restaure l'état du terminal
    endwin();
    return 0;
}
