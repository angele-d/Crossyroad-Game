#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../IA.h"

int main(void){
    Map* map = startMap(15);
    int* p = IA_6(map,6, 8);
    printf("%d, %d \n", p[0],p[1]);
    removeMap(map);
    free(p);
    return 0;
}
