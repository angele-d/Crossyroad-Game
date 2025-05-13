#define MAXRECHERCHE 500
#define INF 10000
typedef struct _case_dijkstra{
    int x;
    int y;
    int prio;
    struct _case_dijkstra * pre;
    bool vu;
} case_dijkstra;