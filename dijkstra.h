#include "lanes.h"
#define MAXRECHERCHE 500
#define INF 10000
#define TEMPSREFLEXIONIA8 100
typedef struct _case_dijkstra{
    int x;
    int y;
    int prio;
    struct _case_dijkstra * pre;
    bool vu;
} case_dijkstra;

case_dijkstra* create_case(int x, int y, int prio, case_dijkstra* pre, bool vu);
bool death(map* map, x,y);
case_dijkstra* case_prio(case_dijkstra** tab, int* index);
void empilage(case_dijkstra** tab, int* index, case_dijkstra* parcours,map* map);
int* dijkstra (Map* map, int Xpoulet, int Ypoulet);