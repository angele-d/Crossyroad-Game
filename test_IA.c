#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "IA.h"

int main(void){
    Map* map = startMap();
    int* p = IA_4(map,6, 8);
    printf("%d, %d \n", p[0],p[1]);
    removeMap(map);
    free(p);
    return 0;
}
