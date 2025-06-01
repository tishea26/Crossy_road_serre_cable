#include "snow/snow.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include <stdlib.h>
#include <string.h>
#include "../src/ui/gui/game.h"
#include "../src/ui/gui/constants.h"


describe(generation){
    int result = get_ground_texture(CROSSY_STONE);
    int result2 = get_obstacle_texture(CROSSY_CAR);
    int result3 = get_obstacle_texture(CROSSY_TRUCK);
    int result4 = get_obstacle_texture(CROSSY_LOG);
    int result5 = get_obstacle_texture(CROSSY_TURTLE);
    it("génère le bon type de texture pour l'obstacle CROSSY_STONE") {
        asserteq(result, GRASS_TEXTURE);
    };
    it("génère le bon type de texture pour l'obstacle CROSSY_CAR") {
        asserteq(result2, CAR_TEXTURE);
    };
    it("génère le bon type de texture pour l'obstacle CROSSY_TRUCK") {
        asserteq(result3, TRUCK_TEXTURE);
    };
    it("génère le bon type de texture pour l'obstacle CROSSY_LOG") {
        asserteq(result4, LOG_TEXTURE);
    };
    it("génère le bon type de texture pour l'obstacle CROSSY_TURTLE") {
        asserteq(result5, TURTLE_TEXTURE);
    };
}

snow_main();
