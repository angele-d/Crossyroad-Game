#include <stdio.h>
#include <stdlib.h>
#include "lanes.h"

int main(){
    Map* map = createMap();
    printMap(map);
    removeMap(map);
    return 0;
}

