#include <stdbool.h>
#include <stdlib.h>

#include "map.h"
#include "utils/stack.h"

/**
 * Recursively generates all permutations of lines and pushes valid maps to the
 * stack
 *
 * @param base_map The base map to modify
 * @param player The player object
 * @param stack The stack to push valid maps to
 * @param batch_size Total number of lines in the batch
 * @param current_line_index Current line being processed (0-based index within
 * batch)
 * @param window_offset Offset in the map window where batch lines start
 */
static void crossy_generate_line_permutations(
    CrossyMap *base_map, CrossyPlayer *player, CrossyMapStack *stack,
    size_t batch_size, size_t current_line_index, size_t window_offset) {
    if (base_map == NULL || stack == NULL) {
        return;
    }

    // All lines have a state
    if (current_line_index >= batch_size) {
        // Move the obstacles in the map
        CrossyMap *final_map         = crossy_copy_map(base_map);
        bool       player_out_of_map = crossy_move_obstacles(final_map, player);
        crossy_stack_push(stack, final_map);

        // The following code doesn't really make sense for now because the
        // player isn't moved whatsoever at each iteration
        // (!player_out_of_map) {
        //     // If the player is not out of the map, push the map to the stack
        //     crossy_stack_push(stack, final_map);
        // } else {
        //     // If the player is out of the map, free the map
        //     crossy_destroy_map(final_map);
        // }
        return;
    }

    size_t map_line_index = window_offset + current_line_index;

    // Get all possible permutations for this line
    unsigned long long total_permutations = 1ULL << base_map->line_size;
    for (unsigned long long permutation = 0; permutation < total_permutations;
         permutation++) {
        CrossyMap *current_map = crossy_copy_map(base_map);
        if (current_map == NULL) {
            // TODO(anise): Handle memory allocation failure
            return;
        }

        // Set the current state of the line based on the permutation
        for (size_t i = 0; i < current_map->line_size; i++) {
            current_map->lines[map_line_index].current_state[i] =
                (permutation >> i) & 1;
        }

        crossy_generate_line_permutations(current_map, player, stack,
                                          batch_size, current_line_index + 1,
                                          window_offset);
        // Free the current map since the recursive call makes its own
        // copies
        crossy_destroy_map(current_map);
        current_map = NULL;
    }
}

CrossyMapStack *crossy_generate_next_maps(CrossyMap *map, CrossyPlayer *player,
                                          CrossyMapStack *stack) {
    if (map == NULL) {
        return NULL;
    }
    stack = stack == NULL ? crossy_create_stack() : stack;
    if (stack == NULL) {
        // TODO(anise): Handle memory allocation failure
        return NULL;
    }

    if (map->remaining_lines - 1 > 0) {
        // Don't need to slide the window, just move the obstacles
        CrossyMap *copied = crossy_copy_map(map);
        if (copied == NULL) {
            // TODO(anise): Handle memory allocation failure
            return stack;
        }
        copied->remaining_lines--;
        // Move the obstacles in the map
        bool player_out_of_map = crossy_move_obstacles(copied, player);
        crossy_stack_push(stack, copied);
        return stack;
    }

    // Generating new maps
    size_t max_batch_size = (map->window_size < CROSSY_MAX_BATCH_SIZE)
                                ? map->window_size
                                : CROSSY_MAX_BATCH_SIZE;

    // For each batch size
    for (size_t batch_size = 1; batch_size < max_batch_size + 1; batch_size++) {
        CrossyMap *slided = crossy_copy_map(map);
        if (slided == NULL) {
            // TODO(anise): Handle memory allocation failure
            return stack;
        }

        slided->remaining_lines = batch_size;

        // Freeing the lines
        for (size_t i = 0; i < batch_size; i++) {
            crossy_destroy_line(slided->lines[i]);
        }

        // Moving the lines down
        for (size_t i = 0; i < slided->window_size - batch_size; i++) {
            slided->lines[i] = slided->lines[i + batch_size];
        }

        // Calculate the window offset (where new lines start)
        size_t window_offset = slided->window_size - batch_size;

        // For each batch type
        for (size_t obstacle_type_index = 0;
             obstacle_type_index < CROSSY_NUMBER_OF_OBSTACLES;
             obstacle_type_index++) {
            CrossyObstacleType obstacle_type =
                CROSSY_OBSTACLE_TYPES[obstacle_type_index];

            CrossyMap *slided_with_type = crossy_copy_map(slided);
            if (slided_with_type == NULL) {
                // TODO(anise): Handle memory allocation failure
                crossy_destroy_map(slided);
                slided = NULL;
                return stack;
            }

            // Initialize all lines in the batch with the selected obstacle type
            for (size_t j = 0; j < batch_size; j++) {
                slided_with_type->lines[window_offset + j].type = obstacle_type;
            }

            // Start recursive generation with the first line in the batch
            crossy_generate_line_permutations(slided_with_type, player, stack,
                                              batch_size, 0, window_offset);

            // Free the template map as we're done with it
            crossy_destroy_map(slided_with_type);
            free(slided_with_type);
            slided_with_type = NULL;
        }

        // Free the slided map as we're done with it
        crossy_destroy_map(slided);
        free(slided);
        slided = NULL;
    }
    return stack;
}
