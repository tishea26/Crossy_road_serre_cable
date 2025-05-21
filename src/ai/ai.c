#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "core/core.h"

typedef struct Path_ {
    int cost; //the cost of the move (Idea from A* algorithm)
    CrossyPlayerDirection dir; //the direction of the move
    struct Path_ *next; //the next move (and the next cost of this next move)
} Path;

// Copy a player
CrossyPlayer *crossy_copy_player_ai(CrossyPlayer *player) {
    CrossyPlayer *copy = malloc(sizeof(CrossyPlayer));
    if (!copy) return NULL;
    if (player == NULL) {
        copy->current_line = 0;
        copy->current_position = 0;
        copy->score = 0;
    } else {
        copy->current_line = player->current_line;
        copy->current_position = player->current_position;
        copy->score = player->score;
    }
    return copy;
}

bool can_go_direction(CrossyMap *map, CrossyPlayer *player,CrossyPlayerDirection dir) {
    CrossyMap *copiedmap = crossy_copy_map(map); //simulation of the map
    CrossyPlayer *copiedplayer = crossy_copy_player_ai(player); //simulation of the player (the ai)
    bool res = true;
    Crossy.move_player(copiedmap,copiedplayer,dir); //move the player in the chosen direction
    Crossy.slide_window(copiedmap); //move the map
    bool out_of_map = (copiedplayer -> current_line > copiedmap -> window_size || copiedplayer -> current_line < 0); //verify the position
    if (Crossy.colliding(copiedmap,copiedplayer) || out_of_map) { //if dead
        res = false;
    }
    out_of_map = (out_of_map || Crossy.move_obstacles(copiedmap,copiedplayer)); //verify another time the position
    if (Crossy.colliding(copiedmap,copiedplayer)) {
        res = false;
    }
    Crossy.destroy_map(copiedmap); //cleaning
    Crossy.destroy_player(copiedplayer); //cleaning
    return res;
}

bool safe(CrossyMap *map, CrossyPlayer *player) {
    CrossyMap *copiedmap = crossy_copy_map(map); //simulation
    CrossyPlayer *copiedplayer = crossy_copy_player_ai(player); //simulation
    bool res = true;
    bool out_of_map = Crossy.move_obstacles(copiedmap,copiedplayer); //move the obstacles and verify if the player is still
                                                                        //in the map
    Crossy.slide_window(copiedmap); //move the window
    out_of_map = (out_of_map || copiedplayer -> current_line > copiedmap -> window_size || copiedplayer -> current_line < 0);
    if (Crossy.colliding(copiedmap,copiedplayer) || out_of_map) { //if dead
        res = false;
    }
    Crossy.destroy_map(copiedmap); //cleaning
    Crossy.destroy_player(copiedplayer); //cleaning
    return res;
}

//the ai tries to make the best score with the greedy approch : if it can go up, it moves up, if no the ai tries to go to the 
//center, then if it is safe he remains where he is, if not it tries to go to the other side, lastly it moves backward, and if
//nothing can be done it moves up to have one more point (if it is sure to die whatever it does)
CrossyPlayerDirection choose_direction_g(CrossyMap *map, CrossyPlayer *player) {
    unsigned int position = player -> current_position;
    unsigned int center = map->line_size / 2;
    bool can_left = can_go_direction(map,player,CROSSY_PLAYER_LEFT);
    bool can_right = can_go_direction(map,player,CROSSY_PLAYER_RIGHT);
    bool can_up = can_go_direction(map,player,CROSSY_PLAYER_UP);
    bool can_down = can_go_direction(map,player,CROSSY_PLAYER_DOWN);
    if (can_up) { //makes point if it can
        return CROSSY_PLAYER_UP;
    }
    if (position <= center && can_left) { //moves to the center
        return CROSSY_PLAYER_LEFT;
    }
    if (position > center && can_right) { //moves to the center
        return CROSSY_PLAYER_RIGHT;
    }
    if (safe(map,player)) { //wait if it is safe
        return CROSSY_PLAYER_NO_MOVE;
    }
    if (can_left) { //moves to the other side
        return CROSSY_PLAYER_LEFT;
    } 
    if (can_right) { //moves to the other side
        return CROSSY_PLAYER_RIGHT;
    }
    if (can_down) { //moves backward
        return CROSSY_PLAYER_DOWN;
    }
    return CROSSY_PLAYER_UP; //no hope
}

void ai_plays_g(void) {
    size_t window = 12;
    size_t line_size = 8;
    CrossyMap *map = Crossy.create_map(window,line_size);
    CrossyPlayer *ai = Crossy.create_player(map);
    CrossyPlayerDirection dir;
    bool out_of_map = false;
    while (!Crossy.colliding(map,ai) && !out_of_map) { //while not dead
        out_of_map = (out_of_map || ai -> current_line > map -> window_size || ai -> current_line < 0); //verify is not dead
        dir = choose_direction_g(map,ai); //choose a direction
        Crossy.move_player(map,ai,dir); //moves in that direction
        Crossy.slide_window(map); //slide the window
        out_of_map = (out_of_map || Crossy.move_obstacles(map,ai)); //verify it is not dead
    } 
    Crossy.destroy_player(ai); //cleaning
    Crossy.destroy_map(map); //cleaning
}
