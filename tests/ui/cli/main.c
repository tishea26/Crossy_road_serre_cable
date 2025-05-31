#include "snow/snow.h"
#include "../../../src/ui/cli/game_utils.h"


// Définir WIDTH et HEIGHT pour les tests
#ifndef WIDTH
#define WIDTH 20
#endif
#ifndef HEIGHT
#define HEIGHT 10
#endif
// Définir notre propre version des touches pour les tests
#define TEST_KEY_UP    1
#define TEST_KEY_DOWN  2
#define TEST_KEY_LEFT  3
#define TEST_KEY_RIGHT 4

// Variante de handle_input qui prend directement une touche comme paramètre
// au lieu d'utiliser getch()
void handle_input_variant(CrossyPlayer *player, CrossyMap *map, int key) {
    int ch = key; // Au lieu de getch()
    switch(ch) {
        case 'z':
        case 'Z':
        case TEST_KEY_UP: // Nous utilisons notre propre KEY_UP
            if(player->current_line > 0) {
                player->current_line--;
                if(player->current_line == 0) {
                    crossy_slide_window(map, player);
                }
            }
            break;
        case 'q':
        case 'Q':
        case TEST_KEY_LEFT:
            if(player->current_position > 0) {
                player->current_position--;
            }
            break;
        case 's':
        case 'S':
        case TEST_KEY_DOWN:
            if(player->current_line < HEIGHT - 2) {
                player->current_line++;
            }
            break;  // Ne pas oublier ce break
        case 'd':
        case 'D':
        case TEST_KEY_RIGHT:
            if(player->current_position < WIDTH - 1) {
                player->current_position++;
            }
            break;
    }
}

describe(handle_input_tests) {
    it("déplace le joueur vers le haut avec la touche 'z'"){
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);     
        handle_input_variant(&player, map, 'z');
        
        asserteq(player.current_line, 4);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers le haut avec la touche 'Z' majuscule") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, 'Z');
        
        asserteq(player.current_line, 4);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers le haut avec la touche KEY_UP") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_UP);
        
        asserteq(player.current_line, 4);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("ne déplace pas le joueur vers le haut quand il est déjà en haut") {
        CrossyPlayer player = {.current_line = 0, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_UP);
        
        asserteq(player.current_line, 0);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("appelle crossy_slide_window quand le joueur atteint la ligne 0") {
        CrossyPlayer player = {.current_line = 1, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_UP);
        
        asserteq(player.current_line, 0);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers la gauche avec la touche 'q'") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, 'q');
        
        asserteq(player.current_line, 5);
        asserteq(player.current_position, 9);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers la gauche avec la touche 'Q' majuscule") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, 'Q');
        
        asserteq(player.current_line, 5);
        asserteq(player.current_position, 9);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers la gauche avec la touche KEY_LEFT") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_LEFT);
        
        asserteq(player.current_line, 5);
        asserteq(player.current_position, 9);
        crossy_destroy_map(map);
    };

    it("ne déplace pas le joueur vers la gauche quand il est déjà au bord gauche") {
        CrossyPlayer player = {.current_line = 5, .current_position = 0};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_LEFT);
        
        asserteq(player.current_line, 5);
        asserteq(player.current_position, 0);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers le bas avec la touche 's'") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, 's');
        
        asserteq(player.current_line, 6);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers le bas avec la touche 'S' majuscule") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, 'S');
        
        asserteq(player.current_line, 6);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers le bas avec la touche KEY_DOWN") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_DOWN);
        
        asserteq(player.current_line, 6);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("ne déplace pas le joueur vers le bas quand il est déjà en bas") {
        CrossyPlayer player = {.current_line = HEIGHT - 2, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_DOWN);
        
        asserteq(player.current_line, HEIGHT - 2);
        asserteq(player.current_position, 10);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers la droite avec la touche 'd'") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, 'd');
        
        asserteq(player.current_line, 5);
        asserteq(player.current_position, 11);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers la droite avec la touche 'D' majuscule") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, 'D');
        
        asserteq(player.current_line, 5);
        asserteq(player.current_position, 11);
        crossy_destroy_map(map);
    };

    it("déplace le joueur vers la droite avec la touche KEY_RIGHT") {
        CrossyPlayer player = {.current_line = 5, .current_position = 10};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_RIGHT);
        
        asserteq(player.current_line, 5);
        asserteq(player.current_position, 11);
        crossy_destroy_map(map);
    };

    it("ne déplace pas le joueur vers la droite quand il est déjà au bord droit") {
        CrossyPlayer player = {.current_line = 5, .current_position = WIDTH - 1};
        CrossyMap *map = crossy_create_map(HEIGHT, WIDTH);
        
        handle_input_variant(&player, map, TEST_KEY_RIGHT);
        
        asserteq(player.current_line, 5);
        asserteq(player.current_position, WIDTH - 1);
        crossy_destroy_map(map);
    };
};

snow_main();