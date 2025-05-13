typedef struct poulet{
    Lane * lane; // Lane on wich the poulet is located;
    int tile; // Tile of the poulet on the lane; number between 3 to 11
    float pos;//Pos of the poulet between 30 and 110.
    int time_went_back; //count the number of time the poulet went back in order to kill him if he went too far back
    bool alive; //check if the poulet is alive;
} Poulet;

Poulet * createPoulet(Lane* lane);
void destroyPoulet(Poulet* p);
void check_if_is_dead(Poulet* poulet); // ! To be called at each game update
void update_pos_Poulet(Poulet* poulet, int time); // ! To be called at each game update to update the pos of the poulet in case of rondins, or to snap its position otherwise
void kill_Poulet(Poulet* poulet);
void move_left(Poulet* poulet);
void move_right(Poulet* poulet);
void move_up(Poulet* poulet, Lane * lane_up); //Also Move time_went_back to 0
void move_down(Poulet* poulet, Lane * lane_down); //Also time_went_back ++
