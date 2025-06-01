#ifndef CROSSY_AI_H
#define CROSSY_AI_H

#include "../core/core.h"

typedef struct Path_ {
    int cost;                       // The cost of the move (idea from A* algorithm)
    CrossyPlayerDirection dir;      // The direction of the move
    struct Path_ *next;             // The next move (and its cost)
} Path;

typedef struct PathL_ {
    Path *p;                        // The path
    struct PathL_ *next;            // The next path in the list
} Path_List;

//
// Path functions
//
Path *create_path(int cost, CrossyPlayerDirection dir);
void destroy_path(Path *p);
Path *add_path(Path *add, Path *p);
Path *last_path(Path *p);
int path_length(Path *p);
CrossyPlayerDirection ieme_direction(Path *p, int i);
Path *copy_path(Path *p);
int total_cost(Path *p);

//
// Path_List functions
//
Path_List *create_path_list(void);
void destroy_path_list(Path_List *pl);
Path_List *add_path_list(Path *add, Path_List *pl);
Path *ieme_path_list(Path_List *pl, int i);
Path_List *ieme_path_list_cell(Path_List *pl, int i);
int path_list_length(Path_List *pl);
Path_List *destroy_ieme_path(Path_List *pl, int i);

//
// Utility functions
//
size_t abs_size_t(size_t a, size_t b);
bool safe(CrossyMap *map, CrossyPlayer *player);
bool can_go_direction(CrossyMap *map, CrossyPlayer *player, CrossyPlayerDirection dir);
bool play_simulation(CrossyMap *map, CrossyPlayer *player, Path *p);
int cost_of_a_move(CrossyMap *map, CrossyPlayer *player, CrossyPlayerDirection dir);
Path_List *make_path_list(CrossyMap *map, CrossyPlayer *player, Path_List *pl, int depth);

//
// AI decision-making functions
//

/**
 * @brief Chooses the next direction to move, based on a greedy approach.
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction_g(CrossyMap *map, CrossyPlayer *player);

/**
 * @brief Chooses the next direction to move, based on a lookahead approach.
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction_la(CrossyMap *map, CrossyPlayer *player);

/**
 * @brief Chooses the next direction to move, based on an optimized lookahead approach. 
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction_la_opti(CrossyMap    *map,
                                               CrossyPlayer *player);

#endif // CROSSY_AI_H
