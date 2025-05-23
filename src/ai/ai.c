#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "core/core.h"

typedef struct Path_ {
    int cost; //the cost of the move (Idea from A* algorithm)
    CrossyPlayerDirection dir; //the direction of the move
    struct Path_ *next; //the next move (and the next cost of this next move)
} Path;

typedef struct PathL_ {
    Path *p; //the path
    struct PathL_ *next; //the next path_list
} Path_List;

Path *create_path(int cost, CrossyPlayerDirection dir) {
    Path *p = malloc(sizeof(Path));
    p -> cost = cost;
    p -> next = NULL;
    p -> dir = dir;
    return p;
}

void destroy_path(Path *p) {
    if (p == NULL) {
        return;
    }
    Path *next = p -> next;
    destroy_path(next);
    free(p);
}

//add another path (add) at the end of the path p
Path *add_path(Path *add, Path *p) {
    if (p == NULL) {
        return add;
    }
    if (p -> next == NULL) {
        p -> next = add;
        return p;
    }
    else {
        return add_path(add, p -> next);
    }
}

Path *last_path(Path *p) {
    if (p == NULL) {
        return NULL;
    }
    if (p -> next == NULL) {
        return p;
    }
    else {
        return last_path(p -> next);
    }
}

int path_length(Path *p){
    if (p == NULL) {
        return 0;
    }
    return 1 + path_length(p -> next);
}

CrossyPlayerDirection ieme_direction(Path *p, int i){
    if (p == NULL || i < 0) {
    return CROSSY_PLAYER_NO_MOVE;
    }
    if (i == 0) {
        return p->dir;
    }
    return ieme_direction(p -> next, i-1);
}

Path *copy_path(Path *p) {
    if (p == NULL) return NULL;
    Path *new_path = create_path(p->cost, p->dir);
    new_path->next = copy_path(p->next);
    return new_path;
}

int total_cost(Path *p) {
    if (p == NULL) {
        return 0;
    }
    return p -> cost + total_cost(p -> next);
}

Path_List *create_path_list(void) {
    Path_List *p = malloc(sizeof(Path_List));
    p -> next = NULL;
    p -> p = NULL;
    return p;
}

void destroy_path_list(Path_List *pl) {
    if (pl == NULL) {
        return;
    }
    Path_List *next = pl -> next;
    destroy_path(pl -> p);
    destroy_path_list(next);
    free(pl);
}

//add a path (add) at the end of the path_list pl
Path_List *add_path_list(Path *add, Path_List *pl) {
    if (pl == NULL) {
        pl = create_path_list();
        pl -> p = add;
        return pl;
    }
    if (pl -> next == NULL) {
        pl -> next = create_path_list();
        pl -> next -> p = add;
        return pl;
    }
    else {
        return add_path_list(add, pl -> next);
    }
}

//return the ieme path in the path list
Path *ieme_path_list(Path_List *pl, int i){
    if (i < 0 || pl == NULL) {
        return NULL;
    }
    if (i == 0) {
        return pl -> p;
    }
    return ieme_path_list(pl -> next, i-1);
}

//return the ieme cell in the path list
Path_List *ieme_path_list_cell(Path_List *pl, int i) {
    if (i < 0 || pl == NULL) {
        return NULL;
    }
    if (i == 0) {
        return pl;
    }
    return ieme_path_list_cell(pl->next, i-1);
}

int path_list_length(Path_List *pl){
    if (pl == NULL) {
        return 0;
    }
    return 1 + path_list_length(pl -> next);
}

Path_List *destroy_ieme_path(Path_List *pl, int i) {
    if (pl == NULL || i < 0 || i >= path_list_length(pl)) {
        return pl; // invalid index
    }
    if (i == 0) {
        Path_List *next = pl->next;
        destroy_path(pl->p);
        free(pl);
        return next;
    }

    Path_List *prev = ieme_path_list_cell(pl, i - 1);
    Path_List *curr = ieme_path_list_cell(pl, i);
    if (prev != NULL && curr != NULL) {
        prev->next = curr->next;
        destroy_path(curr->p);
        free(curr);
    }
    return pl;
}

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

size_t abs_size_t(size_t a, size_t b) {
    return (a > b) ? (a - b) : (b - a);
}

// Calculates the cost of a given move for the AI
// Higher cost means more dangerous or less optimal
// Considers collisions, delayed death, terrain, movement direction, and distance from center
int cost_of_a_move(CrossyMap *map, CrossyPlayer *player, CrossyPlayerDirection dir) {
    CrossyMap *copiedmap = crossy_copy_map(map); //simulation of the map
    CrossyPlayer *copiedplayer = crossy_copy_player_ai(player); //simulation of the player (the ai)
    Crossy.move_player(copiedmap,copiedplayer,dir); 
    Crossy.slide_window(copiedmap);
    int cost = 0;

    if (copiedplayer->current_line == player->current_line &&
    copiedplayer->current_position == player->current_position &&
    dir != CROSSY_PLAYER_NO_MOVE) { //if the player is blocked (by a tree for example)
        cost += 41;
    }
    bool out_of_map = (copiedplayer -> current_line >= copiedmap -> window_size); //verify the position
    out_of_map = (out_of_map || Crossy.move_obstacles(copiedmap,copiedplayer)); //verify another time the position
    if (Crossy.colliding(copiedmap,copiedplayer) || out_of_map) { //if dead
        Crossy.destroy_map(copiedmap);
        Crossy.destroy_player(copiedplayer);
        return 1000000;} 

    if (copiedplayer -> current_line >= 0 && copiedplayer -> current_line < copiedmap -> window_size) { //to avoid bugs
        CrossyObstacleType type = copiedmap -> lines[copiedplayer -> current_line].type;
        if (type == CROSSY_CAR || type == CROSSY_TRUCK) {cost += 40;} //depending on the type of line, different danger level
        else if (type == CROSSY_LOG || type == CROSSY_TURTLE) {cost += 25;}
    }

    if (dir == CROSSY_PLAYER_DOWN) { //Direction-based movement cost
        cost += 50;}
    else if (dir == CROSSY_PLAYER_NO_MOVE) {
        cost += 41;}
    else if (dir == CROSSY_PLAYER_LEFT || dir == CROSSY_PLAYER_RIGHT) {
        cost += 3;}
    else if (dir == CROSSY_PLAYER_UP) {
        cost -= 1;}
        
    bool out_of_map_i;
    for (int i = 0; i < 2; ++i) { // Simulate next 2 moves of obstacles to anticipate delayed death
        Crossy.slide_window(copiedmap);
        out_of_map_i = (copiedplayer -> current_line >= copiedmap -> window_size);
        out_of_map_i = out_of_map_i || Crossy.move_obstacles(copiedmap, copiedplayer);
        if (Crossy.colliding(copiedmap, copiedplayer) || out_of_map_i) {
            cost += 200;
            break;
        }
    }
    cost += abs_size_t(copiedplayer -> current_position,copiedmap -> line_size/2); // Move away from the center is penalized
    Crossy.destroy_map(copiedmap); //cleaning
    Crossy.destroy_player(copiedplayer); //cleaning
    return cost;
}

//transform the map and the player following the given path, and return false if the player is dead
bool play_simulation(CrossyMap *map, CrossyPlayer *player, Path *p) {
    int n = path_length(p);
    bool out_of_map = false;
    for (int i = 0; i<n; i++){
        Crossy.move_player(map,player,ieme_direction(p,i));
        Crossy.slide_window(map); 
        out_of_map = (player -> current_line >= map -> window_size); //verify the position
        out_of_map = (out_of_map || Crossy.move_obstacles(map,player)); //verify another time the position
        if (Crossy.colliding(map,player) || out_of_map){
            return false;
        }
    }
    return true;
}

//transform the Path_List pl (previously filled with up to the 5 possibles moves, depending on the dangerosity of the move)
//in a Path_List with the sequence of the following moves possible, every path having a depth of the given depth
Path_List *make_path_list(CrossyMap *map, CrossyPlayer *player, Path_List *pl, int depth) {
    if (depth == 0) {
        return NULL;
    }
    CrossyPlayerDirection Possible_Moves[] = {CROSSY_PLAYER_LEFT, CROSSY_PLAYER_RIGHT, CROSSY_PLAYER_UP, 
                                        CROSSY_PLAYER_DOWN, CROSSY_PLAYER_NO_MOVE};
    int cost;
    int n = path_list_length(pl);
    CrossyMap *copiedmap = crossy_copy_map(map); //simulation of the map
    CrossyPlayer *copiedplayer = crossy_copy_player_ai(player); //simulation of the player (the ai)
    for (int i = 0; i<n; i++) { //for each path in the path list
        for (int j = 0; j<5; j++){ //for each possible move
            Path *copyi = copy_path(ieme_path_list(pl,i)); 
            cost = play_simulation(copiedmap,copiedplayer,copyi) ? 0 : 1000000; //if the player dies during the simulation (
                                                                                //normally it is impossible)
            cost = cost + cost_of_a_move(copiedmap,copiedplayer,Possible_Moves[j]); 
            if (cost < 100000) { //if the player didn't die because of the move or a previous one
                copyi = add_path(create_path(cost,Possible_Moves[j]),copyi); //we can add the given move to the path
            }
            pl = add_path_list(copyi,pl); 
        }
    }
    pl = make_path_list(map,player,pl,depth - 1); //and we continue to fill the path list until depth = 0
    for (int i = n-1; i >= 0; i--) { //verification that every path has the right length
        if (path_length(ieme_path_list(pl,i)) < depth) {
            destroy_ieme_path(pl,i); //if not, we destroy it : if the player take this path, it is likely possible that it dies
        }
    }
    Crossy.destroy_map(copiedmap);
    Crossy.destroy_player(copiedplayer);
    return pl;
}

CrossyPlayerDirection choose_direction_la(CrossyMap *map, CrossyPlayer *player, int depth) {
    Path_List *pl = create_path_list();
    CrossyPlayerDirection Possible_Moves[] = {CROSSY_PLAYER_LEFT, CROSSY_PLAYER_RIGHT, CROSSY_PLAYER_UP, 
                                        CROSSY_PLAYER_DOWN, CROSSY_PLAYER_NO_MOVE};
    int cost;
    for (int j = 0; j<5; j++){ //for each possible move
        cost = cost_of_a_move(map,player,Possible_Moves[j]); 
        if (cost < 100000) { //if the player didn't die because of the move
            pl = add_path_list(create_path(cost,Possible_Moves[j]),pl); //we can add the given move to the path
        }
    }
    pl = make_path_list(map, player, pl, depth); //pl is initiated, it transforms in a list with the possible paths
    int mincost = total_cost(pl -> p);
    int currentcost;
    Path *bestpath = pl -> p;
    Path *currentpath;
    for (int i = 0; i<path_list_length(pl);i++) { //find the best path
        currentpath = ieme_path_list(pl,i);
        currentcost = total_cost(currentpath);
        if (currentcost < mincost) {
            bestpath = currentpath;
            mincost = currentcost;
        }
    }
    destroy_path_list(pl); //cleaning
    return bestpath -> dir; 
}


bool can_go_direction(CrossyMap *map, CrossyPlayer *player, CrossyPlayerDirection dir) {
    CrossyMap *copiedmap = crossy_copy_map(map); //simulation of the map
    CrossyPlayer *copiedplayer = crossy_copy_player_ai(player); //simulation of the player (the ai)
    bool res = true;
    Crossy.move_player(copiedmap,copiedplayer,dir); //move the player in the chosen direction
    if (copiedplayer == player) {
        res = false;
    }
    Crossy.slide_window(copiedmap); //move the map
    bool out_of_map = (copiedplayer -> current_line >= copiedmap -> window_size); //verify the position
    out_of_map = (out_of_map || Crossy.move_obstacles(copiedmap,copiedplayer)); //verify another time the position
    if (Crossy.colliding(copiedmap,copiedplayer) || out_of_map) { //if dead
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
    Crossy.slide_window(copiedmap); //move the window
    bool out_of_map = Crossy.move_obstacles(copiedmap,copiedplayer); //move the obstacles and verify if the player is still
                                                                        //in the map
    out_of_map = (out_of_map || copiedplayer -> current_line >= copiedmap -> window_size);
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
        return CROSSY_PLAYER_UP;}
    if (position <= center && can_left) { //moves to the center
        return CROSSY_PLAYER_LEFT;}
    if (position > center && can_right) { //moves to the center
        return CROSSY_PLAYER_RIGHT;}
    if (safe(map,player)) { //wait if it is safe
        return CROSSY_PLAYER_NO_MOVE;}
    if (can_left) { //moves to the other side
        return CROSSY_PLAYER_LEFT;} 
    if (can_right) { //moves to the other side
        return CROSSY_PLAYER_RIGHT;}
    if (can_down) { //moves backward
        return CROSSY_PLAYER_DOWN;}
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
        dir = choose_direction_g(map,ai);
        Crossy.move_player(map,ai,dir); 
        Crossy.slide_window(map); 
        out_of_map = (out_of_map || (ai -> current_line >= map -> window_size)); //verify is not dead
        out_of_map = (out_of_map || Crossy.move_obstacles(map,ai)); //verify it is not dead
    } 
    Crossy.destroy_player(ai); //cleaning
    Crossy.destroy_map(map); //cleaning
}


void ai_plays_la(void) {
    size_t window = 12;
    size_t line_size = 8;
    CrossyMap *map = Crossy.create_map(window,line_size);
    CrossyPlayer *ai = Crossy.create_player(map);
    CrossyPlayerDirection dir;
    bool out_of_map = false;
    int depth = 3; //can be modified, the depth of the lookahead algorithm
    while (!Crossy.colliding(map,ai) && !out_of_map) { //while not dead
        dir = choose_direction_la(map,ai,depth);
        Crossy.move_player(map,ai,dir);
        Crossy.slide_window(map);
        out_of_map = (out_of_map || (ai -> current_line >= map -> window_size)); //verify is not dead
        out_of_map = (out_of_map || Crossy.move_obstacles(map,ai)); //verify it is not dead
    } 
    Crossy.destroy_player(ai); //cleaning
    Crossy.destroy_map(map); //cleaning
}
