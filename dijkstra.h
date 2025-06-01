#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "lanes.h"
#define MAXRECHERCHE 500
#define INF 10000
#define TEMPSREFLEXIONIA8 100
typedef struct _cell_dijkstra{
    int x;
    int y;
    int prio;
    struct _cell_dijkstra * pre;
    bool vu;
} cell_dijkstra;

cell_dijkstra* create_case(int x, int y, int prio, cell_dijkstra* pre, bool vu);
bool death(Map* map, int x,int y);
cell_dijkstra* case_prio(cell_dijkstra** tab, int* index);
void empilage(cell_dijkstra** tab, int* index, cell_dijkstra* parcours,Map* map);
int* dijkstra (Map* map, int Xpoulet, int Ypoulet);

#endif
