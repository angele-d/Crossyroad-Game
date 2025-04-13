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
            if(!lane -> obstacle[x] || lane -> type == 'l'){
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
                            attron(COLOR_PAIR(13));
                            mvprintw(i, x, "0");
                            attroff(COLOR_PAIR(13));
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
    if((map -> lane -> coin)[x]){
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
        switch (lane -> type) {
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
    int i =0;
    if(emptyMap(map) || map==NULL){
        fprintf(stderr, "removeLaneFromMap: Map vide\n");
        return;
    }
    while(map->next != NULL){
        attron(COLOR_PAIR(couleur(map -> lane)));
        mvprintw(i, 0, "               ");
        obstaType(i,map->lane);
        coin(map->lane,i);
        if(i==y){
            mvprintw(i, x, "x");
        }
        attroff(COLOR_PAIR(couleur(map -> lane)));
        map = map -> next;
        i+=1;
    }
}

// Fait défiler le fond de couleur toutes les 2 commandes tapées
Map* fond_defil(Map *map,int y, int x,int score) {
    char nextLaneType = laneProba(0);
    switch (nextLaneType){
        case 'p':
            map = addLaneToMap(map,generePrairie(map,score));
            break;
        case 'r':
            map = addLaneToMap(map,genereRoute(map,score));
            coordsToObstacle(map -> lane);
            break;
        case 'l':
            map = addLaneToMap(map,genereRivièreLylipad(map,score));
            break;
        case 'b':
            map = addLaneToMap(map,genereRondins(map,score));
            coordsToObstacle(map -> lane);
            break;
        case 't':
            map = addLaneToMap(map,genereTrain());
            break;    
        default:
            fprintf(stderr,"fond_defil(): switch case: Type non connu\n");
            break;
    }
    removeLaneFromMap(map);
    // Fait défiler avec la nouvelle map
    deplacement(x,y, map);
    return map;
}

// Met à jour les routes et les rondins
void avancement(Map* map){
    updateMap(map,1000);
    while(map != NULL){
        if(map -> lane -> type == 'r' || map -> lane -> type == 'b'){
            coordsToObstacle(map->lane);
        }
        map = map -> next;
    }
}

// Fait avancer si pas d'obstacle
int droit(Map* map,int x,int y,int sens){
    int i;
    int u;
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

// Donne la lane y
Lane* obstacleLily(Map* map,int y){
    while(y>0){
        map = map -> next;
        y--;
    }
    return map -> lane;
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

    avancement(map);
    deplacement(x, y, map);
    
    refresh();
    int ch;
    int passe = 0;
    bool mortPerso = false;
    // Continue jusqu'à ce que l'utilisateur appuie sur 'q'
    while (((ch = getch()) != 'q') && !mortPerso) {
        // Fait défiler une fois sur deux
        if(passe==2){
            passe = 0;
            y +=1;
            score += 1;
            map = fond_defil(map,y,x,score);
        }
        else{
            passe += 1;
        }
        if(x < 1 || x > 14 || y > 13 || y < 2){
            break;
        }
        Lane* lan = obstacleLily(map,y);
        bool* obs = malloc(VIEWLENGTH * sizeof(bool));
        if(lan -> type == 'b'){
            memcpy(obs, lan->obstacle, VIEWLENGTH * sizeof(bool));
        }
        avancement(map);
        lan = obstacleLily(map,y);
        if(lan -> type == 'b'){
            if (memcmp(obs, lan->obstacle, VIEWLENGTH * sizeof(bool)) != 0){
                if(lan -> direction){
                    x += 1;
                }
                else{
                    x -= 1;
                }
            }
        }
        free(obs);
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
        if(mort(map,x,y)){
            mortPerso = true;
            break;
        }
        else{
            deplacement(x, y, map);
            refresh();
        }
    }
    clear();
    mvprintw(15, 10, "Voici votre score : %d",score);
    mvprintw(16, 10, "Voici vos pièces : %d",coin);
    mvprintw(17, 10, "Appuyer sur 'Echap'");
    refresh();
    removeMap(map);
}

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

    init_pair(11, COLOR_YELLOW, COLOR_GREEN);// Prairie
    init_pair(12, COLOR_YELLOW, COLOR_BLUE);// Lilypad
    init_pair(13, COLOR_YELLOW, COLOR_WHITE);// Train
    init_pair(14, COLOR_YELLOW, COLOR_BLACK);// Voiture
    init_pair(15, COLOR_YELLOW, COLOR_BLUE);// Rondins

    // Désactive le traitement normal des entrées clavier
    raw();
    // Active les flèches
    keypad(stdscr, TRUE);
    int ch;
    menu();
    while (((ch = getch()) != '2')) {
        afficher_bande_de_couleur();
        ch = getch();
        clear();
        menu();
    }
    // Termine la session ncurses et restaure l'état du terminal
    endwin();
    return 0;
}
