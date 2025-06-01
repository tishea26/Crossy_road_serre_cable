#include "ai.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "../core/core.h"

typedef struct Path_ {
    int                   cost; // the cost of the move (Idea from A* algorithm)
    CrossyPlayerDirection dir;  // the direction of the move
    struct Path_ *next; // the next move (and the next cost of this next move)
} Path;

typedef struct PathL_ {
    Path          *p;    // the path
    struct PathL_ *next; // the next path_list
} Path_List;

void print_direction(CrossyPlayerDirection dir) {
    if (dir == CROSSY_PLAYER_LEFT) {
        printf(" left ");
    }
    if (dir == CROSSY_PLAYER_RIGHT) {
        printf(" right ");
    }
    if (dir == CROSSY_PLAYER_UP) {
        printf(" up ");
    }
    if (dir == CROSSY_PLAYER_DOWN) {
        printf(" down ");
    }
    if (dir == CROSSY_PLAYER_NO_MOVE) {
        printf(" no move ");
    }
}

Path *create_path(int cost, CrossyPlayerDirection dir) {
    Path *p = malloc(sizeof(Path));
    p->cost = cost;
    p->next = NULL;
    p->dir  = dir;
    return p;
}

void destroy_path(Path *p) {
    if (p == NULL) {
        return;
    }
    Path *next = p->next;
    destroy_path(next);
    free(p);
}

// add another path (add) at the end of the path p
Path *add_path(Path *add, Path *p) {
    if (p == NULL) {
        return add;
    }
    Path *head = p;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = add;
    return head;
}

Path *last_path(Path *p) {
    if (p == NULL) {
        return NULL;
    }
    if (p->next == NULL) {
        return p;
    } else {
        return last_path(p->next);
    }
}

int path_length(Path *p) {
    if (p == NULL) {
        return 0;
    }
    return 1 + path_length(p->next);
}

CrossyPlayerDirection ieme_direction(Path *p, int i) {
    if (p == NULL || i < 0) {
        return CROSSY_PLAYER_NO_MOVE;
    }
    if (i == 0) {
        return p->dir;
    }
    return ieme_direction(p->next, i - 1);
}

Path *copy_path(Path *p) {
    if (p == NULL)
        return NULL;
    Path *new_path = create_path(p->cost, p->dir);
    new_path->next = copy_path(p->next);
    return new_path;
}

int total_cost(Path *p) {
    if (p == NULL) {
        return 0;
    }
    return p->cost + total_cost(p->next);
}

Path_List *create_path_list(void) {
    Path_List *p = malloc(sizeof(Path_List));
    p->next      = NULL;
    p->p         = NULL;
    return p;
}

void destroy_path_list(Path_List *pl) {
    if (pl == NULL) {
        return;
    }
    Path_List *next = pl->next;
    destroy_path(pl->p);
    destroy_path_list(next);
    free(pl);
}

// add a path (add) at the end of the path_list pl
Path_List *add_path_list(Path *add, Path_List *pl) {
    if (pl == NULL) {
        Path_List *new_list = create_path_list();
        new_list->p         = add;
        return new_list;
    }
    Path_List *curr = pl;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    Path_List *new_node = create_path_list();
    new_node->p         = add;
    curr->next          = new_node;
    return pl;
}

// return the ieme path in the path list
Path *ieme_path_list(Path_List *pl, int i) {
    if (i < 0 || pl == NULL) {
        return NULL;
    }
    if (i == 0) {
        return pl->p;
    }
    return ieme_path_list(pl->next, i - 1);
}

// return the ieme cell in the path list
Path_List *ieme_path_list_cell(Path_List *pl, int i) {
    if (i < 0 || pl == NULL) {
        return NULL;
    }
    if (i == 0) {
        return pl;
    }
    return ieme_path_list_cell(pl->next, i - 1);
}

int path_list_length(Path_List *pl) {
    if (pl == NULL) {
        return 0;
    }
    return 1 + path_list_length(pl->next);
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
    if (!copy)
        return NULL;
    if (player == NULL) {
        copy->current_line     = 0;
        copy->current_position = 0;
        copy->score            = 0;
    } else {
        copy->current_line     = player->current_line;
        copy->current_position = player->current_position;
        copy->score            = player->score;
    }
    return copy;
}

size_t abs_size_t(size_t a, size_t b) { return (a > b) ? (a - b) : (b - a); }

// Calculates the cost of a given move for the AI
// Higher cost means more dangerous or less optimal
// Considers collisions, delayed death, terrain, movement direction, and
// distance from center
int cost_of_a_move(CrossyMap *map, CrossyPlayer *player,
                   CrossyPlayerDirection dir) {
    CrossyMap    *copiedmap = crossy_copy_map(map); // simulation of the map
    CrossyPlayer *copiedplayer =
        crossy_copy_player_ai(player); // simulation of the player (the ai)
    Crossy.move_player(copiedmap, copiedplayer, dir);
    int cost = 0;

    if (copiedplayer->current_line == player->current_line &&
        copiedplayer->current_position == player->current_position &&
        dir != CROSSY_PLAYER_NO_MOVE) { // if the player is blocked (by a tree
                                        // for example)
        cost += 40;
    }
    bool out_of_map = false;
    out_of_map =
        Crossy.move_obstacles(copiedmap, copiedplayer); // verify the position
    if (out_of_map) {
    }
    if (Crossy.colliding(copiedmap, copiedplayer) || out_of_map) { // if dead
        Crossy.destroy_map(copiedmap);
        Crossy.destroy_player(copiedplayer);
        cost = 1000000;
        return cost;
    }

    if (dir == CROSSY_PLAYER_DOWN) { // Direction-based movement cost
        cost += 100;
    } else if (dir == CROSSY_PLAYER_NO_MOVE) {
        cost += 40;
    } else if (dir == CROSSY_PLAYER_LEFT || dir == CROSSY_PLAYER_RIGHT) {
        cost += 30;
    } else if (dir == CROSSY_PLAYER_UP) {
        if (cost < 10) {
            cost = 0;
        } else {
            cost = cost - 10;
        }
    }
    bool out_of_map_i = false;
    for (int i = 0; i < 50; i++) { // Simulate next 50 moves of obstacles to
                                   // anticipate delayed death
        out_of_map_i = Crossy.move_obstacles(
            copiedmap, copiedplayer); // verify the position
        if (Crossy.colliding(copiedmap, copiedplayer) || out_of_map_i) {
            cost += 200;
            break;
        }
    }
    cost += 10 * abs_size_t(copiedplayer->current_position,
                            copiedmap->line_size /
                                2); // Move away from the center is penalized
    Crossy.destroy_map(copiedmap);  // cleaning
    Crossy.destroy_player(copiedplayer); // cleaning
    return cost;
}

// transform the map, the player and the current position following the given
// path, and return false if the player is dead
bool play_simulation(CrossyMap *map, CrossyPlayer *player, Path *p) {
    int  n          = path_length(p);
    bool out_of_map = false;
    for (int i = 0; i < n; i++) {
        CrossyPlayerDirection current_dir = ieme_direction(p, i);
        Crossy.move_player(map, player, current_dir);
        out_of_map = Crossy.move_obstacles(map, player); // verify the position
        if (Crossy.colliding(map, player) || out_of_map) {
            return false;
        }
    }
    return true;
}

///////////////////////////////////////FIRST LOOKAHEAD
/// AI///////////////////////////////////////////////////////////

// transform the Path_List pl (previously filled with up to the 5 possibles
// moves, depending on the dangerosity of the move) in a Path_List with the
// sequence of the following moves possible, every path having a depth of the
// given depth
Path_List *make_path_list(CrossyMap *map, CrossyPlayer *player, Path_List *pl,
                          int depth) {
    if (depth == 0) {
        return pl;
    }
    Path_List *new_pl = create_path_list(); // new list to stock new branch
    CrossyPlayerDirection Possible_Moves[] = {
        CROSSY_PLAYER_LEFT, CROSSY_PLAYER_RIGHT, CROSSY_PLAYER_UP,
        CROSSY_PLAYER_DOWN, CROSSY_PLAYER_NO_MOVE};
    int n = path_list_length(pl);
    for (int i = 0; i < n; i++) { // for every path in pl
        Path *base_path = ieme_path_list(pl, i);
        for (int j = 0; j < 5; j++) {
            CrossyMap    *copiedmap    = crossy_copy_map(map);
            CrossyPlayer *copiedplayer = crossy_copy_player_ai(player);
            Path         *copiedpath   = copy_path(base_path);
            bool          alive =
                play_simulation(copiedmap, copiedplayer,
                                copiedpath); // simulation of the current path
            int cost = alive ? cost_of_a_move(copiedmap, copiedplayer,
                                              Possible_Moves[j])
                             : 1000000;
            if (cost < 100000) { // if ia is still alive after the simulation
                                 // and the next move is safe
                copiedpath =
                    add_path(create_path(cost, Possible_Moves[j]), copiedpath);
                new_pl = add_path_list(copiedpath,
                                       new_pl); // we can add it to the new pl
            } else {
                destroy_path(
                    copiedpath); // if not, it is not useful, it is destroyed
            }
            Crossy.destroy_map(copiedmap);       // cleaning
            Crossy.destroy_player(copiedplayer); // cleaning
        }
    }
    destroy_path_list(pl); // cleaning the old pl : only new_pl is now useful :
                           // avoid duplicated moves and empty moves
    new_pl = make_path_list(map, player, new_pl,
                            depth - 1); // filling the new path list
    int m  = path_list_length(new_pl);
    for (int i = m - 1; i >= 0;
         i--) { // verification that every path has the right length
        if (path_length(ieme_path_list(new_pl, i)) < depth) {
            new_pl = destroy_ieme_path(new_pl, i);
        }
    }
    return new_pl;
}

CrossyPlayerDirection choose_direction_la(CrossyMap    *map,
                                          CrossyPlayer *player) {
    int depth = 3; // can be modified, the depth of the lookahead algorithm
    Path_List            *pl               = create_path_list();
    CrossyPlayerDirection Possible_Moves[] = {
        CROSSY_PLAYER_LEFT, CROSSY_PLAYER_RIGHT, CROSSY_PLAYER_UP,
        CROSSY_PLAYER_DOWN, CROSSY_PLAYER_NO_MOVE};
    int cost;
    for (int j = 0; j < 5; j++) { // for each possible move
        cost = cost_of_a_move(map, player, Possible_Moves[j]);
        if (cost < 10000) { // if the player didn't die because of the move
            pl = add_path_list(create_path(cost, Possible_Moves[j]),
                               pl); // we can add the given move to the path
        }
    }
    pl = make_path_list(map, player, pl,
                        depth); // pl is initiated, it transforms in a list with
                                // the possible paths
    if (pl == NULL || pl->p == NULL) {
        destroy_path_list(pl);
        return CROSSY_PLAYER_UP;
    }
    int   mincost = total_cost(pl->p);
    int   currentcost;
    Path *bestpath = pl->p;
    Path *currentpath;
    for (int i = 0; i < path_list_length(pl); i++) { // find the best path
        currentpath = ieme_path_list(pl, i);
        currentcost = total_cost(currentpath);
        if (currentcost < mincost) {
            bestpath = currentpath;
            mincost  = currentcost;
        }
    }
    CrossyPlayerDirection bestdir = bestpath->dir;
    destroy_path_list(pl);
    return bestdir;
}

///////////////////////////////////////OPTIMIZED LOOKAHEAD
/// AI///////////////////////////////////////////////////////////

// transform the Path_List pl (previously filled with up to the 5 possibles
// moves, depending on the dangerosity of the move) in a Path_List with the
// sequence of the following moves possible, every path having a depth of the
// given depth
Path_List *make_path_list_opti(CrossyMap *map, CrossyPlayer *player,
                               Path_List *pl, int depth, bool **visited) {
    if (depth == 0) {
        return pl;
    }
    Path_List *new_pl = create_path_list(); // new list to stock new branch
    CrossyPlayerDirection Possible_Moves[] = {
        CROSSY_PLAYER_LEFT, CROSSY_PLAYER_RIGHT, CROSSY_PLAYER_UP,
        CROSSY_PLAYER_DOWN, CROSSY_PLAYER_NO_MOVE};
    int n = path_list_length(pl);
    for (int i = 0; i < n; i++) { // for every path in pl
        Path *base_path = ieme_path_list(pl, i);
        for (int j = 0; j < 5; j++) {
            CrossyMap    *copiedmap    = crossy_copy_map(map);
            CrossyPlayer *copiedplayer = crossy_copy_player_ai(player);
            Path         *copiedpath   = copy_path(base_path);
            bool          alive =
                play_simulation(copiedmap, copiedplayer,
                                copiedpath); // simulation of the current path
            int    cost = alive ? cost_of_a_move(copiedmap, copiedplayer,
                                                 Possible_Moves[j])
                                : 1000000;
            size_t x    = copiedplayer->current_line;
            size_t y    = copiedplayer->current_position;
            if (x > 0 && y > 0) {
                if (x < map->window_size && y < map->line_size &&
                    cost < 100000 && !visited[x][y]) {
                    copiedpath = add_path(create_path(cost, Possible_Moves[j]),
                                          copiedpath);
                    new_pl     = add_path_list(
                        copiedpath, new_pl); // we can add it to the new pl
                    visited[x][y] = true;
                } else {
                    destroy_path(copiedpath);
                }
            } else {
                destroy_path(
                    copiedpath); // if not, it is not useful, it is destroyed
            }
            Crossy.destroy_map(copiedmap);       // cleaning
            Crossy.destroy_player(copiedplayer); // cleaning
        }
    }
    destroy_path_list(pl); // cleaning the old pl : only new_pl is now useful :
                           // avoid duplicated and empty moves
    new_pl = make_path_list_opti(map, player, new_pl, depth - 1,
                                 visited); // filling the new path list
    int m  = path_list_length(new_pl);
    for (int i = m - 1; i >= 0;
         i--) { // verification that every path has the right length
        if (path_length(ieme_path_list(new_pl, i)) < depth) {
            new_pl = destroy_ieme_path(new_pl, i);
        }
    }
    return new_pl;
}

CrossyPlayerDirection choose_direction_la_opti(CrossyMap    *map,
                                               CrossyPlayer *player) {
    int depth = 5; // can be modified, the depth of the lookahead algorithm
    Path_List            *pl               = create_path_list();
    CrossyPlayerDirection Possible_Moves[] = {
        CROSSY_PLAYER_LEFT, CROSSY_PLAYER_RIGHT, CROSSY_PLAYER_UP,
        CROSSY_PLAYER_DOWN, CROSSY_PLAYER_NO_MOVE};
    int    Direction[5][2] = {{0, -1}, {0, 1}, {1, 0}, {-1, 0}, {0, 0}};
    bool **visited         = malloc(map->window_size *
                                    sizeof(bool *)); // array of the visited squares
    for (size_t i = 0; i < map->window_size; i++) {
        visited[i] = calloc(map->line_size, sizeof(bool));
    }
    size_t x      = player->current_line;
    size_t y      = player->current_position;
    visited[x][y] = true;
    int cost;
    for (int j = 0; j < 5; j++) { // for each possible move
        cost             = cost_of_a_move(map, player, Possible_Moves[j]);
        size_t visited_x = x + Direction[j][0];
        size_t visited_y = y + Direction[j][1];
        if (visited_x < map->window_size && visited_y < map->line_size &&
            cost < 10000) {
            pl = add_path_list(create_path(cost, Possible_Moves[j]), pl);
            visited[visited_x][visited_y] = true;
        }
    }
    pl = make_path_list_opti(map, player, pl, depth,
                             visited); // pl is initiated, it transforms in a
                                       // list with the possible paths
    if (pl == NULL || pl->p == NULL) {
        if (pl == NULL) {
            return CROSSY_PLAYER_UP;
        }
        destroy_path_list(pl);
        return CROSSY_PLAYER_UP;
    }
    int   mincost = total_cost(pl->p);
    int   currentcost;
    Path *bestpath = pl->p;
    Path *currentpath;
    for (int i = 0; i < path_list_length(pl); i++) { // find the best path
        currentpath = ieme_path_list(pl, i);
        currentcost = total_cost(currentpath);
        if (currentcost < mincost) {
            bestpath = currentpath;
            mincost  = currentcost;
        }
    }
    for (size_t i = 0; i < map->line_size; i++) {
        free(visited[i]);
    }
    free(visited);
    CrossyPlayerDirection bestdir = bestpath->dir;
    destroy_path_list(pl);
    return bestdir;
}

///////////////////////////////////////GREEDY
/// AI///////////////////////////////////////////////////////////

bool safe(CrossyMap *map, CrossyPlayer *player) {
    CrossyMap    *copiedmap    = crossy_copy_map(map);          // simulation
    CrossyPlayer *copiedplayer = crossy_copy_player_ai(player); // simulation
    bool          res          = true;
    bool          out_of_map;
    for (int i = 0; i < 50; i++) {
        out_of_map = (Crossy.move_obstacles(
            copiedmap, copiedplayer)); // verify the position
        if (Crossy.colliding(copiedmap, copiedplayer) || out_of_map) { // if
                                                                       // dead
            res = false;
        }
    }
    Crossy.destroy_map(copiedmap);       // cleaning
    Crossy.destroy_player(copiedplayer); // cleaning
    return res;
}

bool can_go_direction(CrossyMap *map, CrossyPlayer *player,
                      CrossyPlayerDirection dir) {
    CrossyMap    *copiedmap = crossy_copy_map(map); // simulation of the map
    CrossyPlayer *copiedplayer =
        crossy_copy_player_ai(player); // simulation of the player (the ai)
    bool res = true;
    Crossy.move_player(copiedmap, copiedplayer,
                       dir); // move the player in the chosen direction
    if (copiedplayer == player) {
        res = false;
    }
    bool out_of_map = false;
    out_of_map =
        Crossy.move_obstacles(copiedmap, copiedplayer); // verify the position
    if (Crossy.colliding(copiedmap, copiedplayer) || out_of_map) { // if dead
        res = false;
    }
    res = (res && safe(copiedmap, copiedplayer));
    Crossy.destroy_map(copiedmap);       // cleaning
    Crossy.destroy_player(copiedplayer); // cleaning
    return res;
}

// the ai tries to make the best score with the greedy approch : if it can go
// up, it moves up, if no the ai tries to go to the center, then if it is safe
// he remains where he is, if not it tries to go to the other side, lastly it
// moves backward, and if nothing can be done it moves up to have one more point
// (if it is sure to die whatever it does)
CrossyPlayerDirection choose_direction_g(CrossyMap *map, CrossyPlayer *player) {
    unsigned int position  = player->current_position;
    unsigned int center    = map->line_size / 2;
    bool         can_left  = can_go_direction(map, player, CROSSY_PLAYER_LEFT);
    bool         can_right = can_go_direction(map, player, CROSSY_PLAYER_RIGHT);
    bool         can_up    = can_go_direction(map, player, CROSSY_PLAYER_UP);
    bool         can_down  = can_go_direction(map, player, CROSSY_PLAYER_DOWN);
    if (can_up) { // makes point if it can
        return CROSSY_PLAYER_UP;
    }
    if (position <= center && can_left) { // moves to the center
        return CROSSY_PLAYER_LEFT;
    }
    if (position > center && can_right) { // moves to the center
        return CROSSY_PLAYER_RIGHT;
    }
    if (safe(map, player)) { // wait if it is safe
        return CROSSY_PLAYER_NO_MOVE;
    }
    if (can_left) { // moves to the other side
        return CROSSY_PLAYER_LEFT;
    }
    if (can_right) { // moves to the other side
        return CROSSY_PLAYER_RIGHT;
    }
    if (can_down) { // moves backward
        return CROSSY_PLAYER_DOWN;
    }
    return CROSSY_PLAYER_UP; // no hope
}
