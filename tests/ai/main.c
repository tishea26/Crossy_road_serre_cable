#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "core/ai.h"
#include "core/core.h"
#include "snow/snow.h"

describe(ai) {
    it("should create and destroy a Path") {
        Path *p = create_path(5, CROSSY_DIRECTION_UP);
        asserteq(p->cost, 5);
        asserteq(p->dir, CROSSY_DIRECTION_UP);
        assert(p->next == NULL);
        destroy_path(p); // memory check with valgrind
    }

    it("should chain paths and compute length") {
        Path *p1 = create_path(1, CROSSY_DIRECTION_LEFT);
        Path *p2 = create_path(2, CROSSY_DIRECTION_RIGHT);
        Path *p = add_path(p2, p1); // p1 -> p2

        asserteq(path_length(p), 2);
        asserteq(last_path(p)->cost, 2);
        destroy_path(p);
    }

    it("should copy a path correctly") {
        Path *p1 = create_path(3, CROSSY_DIRECTION_DOWN);
        Path *p2 = create_path(2, CROSSY_DIRECTION_LEFT);
        Path *p = add_path(p2, p1);

        Path *copy = copy_path(p);
        asserteq(path_length(copy), 2);
        asserteq(total_cost(copy), 5);
        destroy_path(p);
        destroy_path(copy);
    }

    it("should handle Path_List creation and indexing") {
        Path *p1 = create_path(1, CROSSY_DIRECTION_UP);
        Path *p2 = create_path(2, CROSSY_DIRECTION_DOWN);

        Path_List *pl = create_path_list();
        pl = add_path_list(p1, pl);
        pl = add_path_list(p2, pl);

        asserteq(path_list_length(pl), 2);
        Path *f = ieme_path_list(pl, 0);
        asserteq(f->cost, 2); // LIFO insert order

        pl = destroy_ieme_path(pl, 0);
        asserteq(path_list_length(pl), 1);
        destroy_path_list(pl);
    }

    it("should return correct abs_size_t") {
        asserteq(abs_size_t(10, 3), 7);
        asserteq(abs_size_t(3, 10), 7);
        asserteq(abs_size_t(5, 5), 0);
    }

    it("should determine if a move is safe or possible") {
        CrossyMap *map    = crossy_create_map(5, 10);
        CrossyPlayer *plr = crossy_create_player(map);

        // Assume default empty map is safe
        assert(safe(map, plr));

        crossy_destroy_player(plr);
        crossy_destroy_map(map);
    }

    it("should simulate a valid path with play_simulation") {
        CrossyMap *map    = crossy_create_map(5, 10);
        CrossyPlayer *plr = crossy_create_player(map);

        Path *p1 = create_path(1, CROSSY_DIRECTION_UP);
        Path *p2 = create_path(1, CROSSY_DIRECTION_RIGHT);
        Path *path = add_path(p2, p1);

        assert(play_simulation(map, plr, path));

        destroy_path(path);
        crossy_destroy_player(plr);
        crossy_destroy_map(map);
    }

    it("should compute cost of a valid move") {
        CrossyMap *map    = crossy_create_map(5, 10);
        CrossyPlayer *plr = crossy_create_player(map);

        int cost = cost_of_a_move(map, plr, CROSSY_DIRECTION_LEFT);
        assert(cost >= 0); // could be 1, 0, etc. depending on logic

        crossy_destroy_player(plr);
        crossy_destroy_map(map);
    }

    it("should create a valid path list with make_path_list") {
        CrossyMap *map    = crossy_create_map(5, 10);
        CrossyPlayer *plr = crossy_create_player(map);

        Path_List *pl = make_path_list(map, plr, NULL, 2);
        assert(pl != NULL);
        assert(path_list_length(pl) >= 0);

        destroy_path_list(pl);
        crossy_destroy_player(plr);
        crossy_destroy_map(map);
    }

    it("should return valid direction from AI functions") {
        CrossyMap *map    = crossy_create_map(5, 10);
        CrossyPlayer *plr = crossy_create_player(map);

        CrossyPlayerDirection d1 = choose_direction_g(map, plr);
        CrossyPlayerDirection d2 = choose_direction_la(map, plr);
        CrossyPlayerDirection d3 = choose_direction_la_opti(map, plr);

        assert(d1 >= 0 && d1 <= CROSSY_DIRECTION_NO_MOVE);
        assert(d2 >= 0 && d2 <= CROSSY_DIRECTION_NO_MOVE);
        assert(d3 >= 0 && d3 <= CROSSY_DIRECTION_NO_MOVE);

        crossy_destroy_player(plr);
        crossy_destroy_map(map);
    }
}

snow_main();
