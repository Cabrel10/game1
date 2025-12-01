#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "types.h"
#include "snake.h"
#include "food.h"
#include "graphics.h"
#include <stdbool.h>

/* Structure du jeu */
typedef struct {
    Snake* snake;
    Food* food;
    GameState state;
    int score;
    int high_score;
    int level;
    float transition_timer;
    bool should_quit;
} Game;

/* Fonctions de gestion du jeu */
Game* game_create();
void game_destroy(Game* game);
void game_init(Game* game);
void game_update(Game* game, float delta_time);
void game_draw(Game* game, GraphicsContext* ctx);
void game_reset(Game* game);
void game_pause(Game* game);
void game_resume(Game* game);
void game_over(Game* game);
int game_calculate_speed(int level);
void game_check_level_up(Game* game);
void game_update_high_score(Game* game);

#endif // GAME_LOGIC_H
