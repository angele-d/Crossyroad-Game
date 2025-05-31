#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../IA.h"

int main(void){
    Map* map = startMap(15);
    int* p1 = IA_1(map,6,8);
    printf("%d, %d \n", p1[0],p1[1]);
    int* p2 = IA_2(map,6,8);
    printf("%d, %d \n", p2[0],p2[1]);
    int* p3 = IA_3(map,6,8);
    printf("%d, %d \n", p3[0],p3[1]);
    int* p4 = IA_4(map,6,8);
    printf("%d, %d \n", p4[0],p4[1]);
    int* p5 = IA_5(map,6,8);
    printf("%d, %d \n", p5[0],p5[1]);
    int* p6 = IA_6(map,6,8);
    printf("%d, %d \n", p6[0],p6[1]);
    int* p7 = IA_7(map,6,8);
    printf("%d, %d \n", p7[0],p7[1]);
    int* p8 = IA_8(map,6,8);
    printf("%d, %d \n", p8[0],p8[1]);
    removeMap(map);
    free(p1);
    free(p2);
    free(p3);
    free(p4);
    free(p5);
    free(p6);
    free(p7);
    free(p8);
    return 0;
}
