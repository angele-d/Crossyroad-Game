#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../poulet.h"

int main(void){
    Map* map = startMap(15);
    Lane* l = laneY(map,7);
    Lane* lb = laneY(map,6);
    Lane* la = laneY(map,8);
    Poulet* poulet =createPoulet(l);
    check_if_is_dead(poulet);
    update_pos_Poulet(poulet,100);
    move_left(poulet);
    move_right(poulet);
    move_up(poulet,la);
    move_down(poulet,lb);
    kill_Poulet(poulet);
    destroyPoulet(poulet);
    removeMap(map);
    return 0;
}
