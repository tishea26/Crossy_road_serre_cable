#ifndef CROSSY_AI_H
#define CROSSY_AI_H

#include "../core/core.h"

/**
 * @brief Chooses the next direction to move, based on the map and player state
 * and a greedy approch.
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction_g(CrossyMap *map, CrossyPlayer *player);

/**
 * @brief Chooses the next direction to move, based on the map and player state
 * and a lookahead approch.
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction_la(CrossyMap *map, CrossyPlayer *player);

/**
 * @brief Chooses the next direction to move, based on the map and player state
 * and a optimized lookahead approch.
 * @param map The current map
 * @param player The AI player
 * @return Direction to move the player
 */
CrossyPlayerDirection choose_direction_la_opti(CrossyMap    *map,
                                               CrossyPlayer *player);

#endif // CROSSY_AI_H
