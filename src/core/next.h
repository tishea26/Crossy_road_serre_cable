#ifndef CROSSY_CORE_NEXT_H
#define CROSSY_CORE_NEXT_H

#include "map.h"
#include "utils/stack.h"

/**
 * @brief Generates all possible maps from the given map and pushes them to the
 * stack
 * @param map The base map to modify
 * @param player The player object
 * @param stack The stack to push valid maps to
 * @return The stack with all valid maps
 */
CrossyMapStack *crossy_generate_next_maps(CrossyMap *map, CrossyPlayer *player,
                                          CrossyMapStack *stack);

#endif // CROSSY_CORE_NEXT_H
