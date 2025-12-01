#include "game_logic.h"
#include "config.h"
#include "colors.h"
#include <stdlib.h>
#include <stdio.h>

/* Créer le jeu */
Game* game_create() {
    Game* game = (Game*)malloc(sizeof(Game));
    if (!game) return NULL;
    
    game->snake = snake_create(GRID_WIDTH / 2, GRID_HEIGHT / 2, INITIAL_SNAKE_LENGTH);
    game->food = food_create();
    game->state = GAME_STATE_MENU;
    game->score = 0;
    game->high_score = 0;
    game->level = 1;
    game->transition_timer = 0.0f;
    game->should_quit = false;
    
    if (!game->snake || !game->food) {
        game_destroy(game);
        return NULL;
    }
    
    return game;
}

/* Détruire le jeu */
void game_destroy(Game* game) {
    if (!game) return;
    
    if (game->snake) snake_destroy(game->snake);
    if (game->food) food_destroy(game->food);
    
    free(game);
}

/* Initialiser le jeu */
void game_init(Game* game) {
    game->state = GAME_STATE_PLAYING;
    game->score = 0;
    game->level = 1;
    
    snake_reset(game->snake, GRID_WIDTH / 2, GRID_HEIGHT / 2, INITIAL_SNAKE_LENGTH);
    snake_set_speed(game->snake, INITIAL_SPEED);
    food_spawn(game->food, game->snake);
}

/* Calculer la vitesse selon le niveau */
int game_calculate_speed(int level) {
    int speed = INITIAL_SPEED - ((level - 1) * SPEED_DECREASE);
    if (speed < MIN_SPEED) speed = MIN_SPEED;
    return speed;
}

/* Vérifier le passage de niveau */
void game_check_level_up(Game* game) {
    int required_score = game->level * POINTS_PER_LEVEL;
    
    if (game->score >= required_score) {
        game->level++;
        game->state = GAME_STATE_LEVEL_TRANSITION;
        game->transition_timer = 0.0f;
        
        // Augmenter la vitesse
        int new_speed = game_calculate_speed(game->level);
        snake_set_speed(game->snake, new_speed);
    }
}

/* Mettre à jour le meilleur score */
void game_update_high_score(Game* game) {
    if (game->score > game->high_score) {
        game->high_score = game->score;
    }
}

/* Mettre à jour le jeu */
void game_update(Game* game, float delta_time) {
    switch (game->state) {
        case GAME_STATE_PLAYING:
            // Mettre à jour le serpent
            snake_update(game->snake, delta_time);
            
            // Mettre à jour la nourriture
            food_update(game->food, delta_time);
            
            // Vérifier collision avec les murs
            if (snake_check_wall_collision(game->snake)) {
                game_over(game);
                return;
            }
            
            // Vérifier collision avec soi-même
            if (snake_check_self_collision(game->snake)) {
                game_over(game);
                return;
            }
            
            // Vérifier collision avec la nourriture
            Position head_pos = snake_get_head_position(game->snake);
            if (game->food->is_active && 
                head_pos.x == game->food->pos.x && 
                head_pos.y == game->food->pos.y) {
                
                // Ajouter les points
                int points = food_get_points(game->food);
                game->score += points;
                
                if (points > 0) {
                    snake_grow(game->snake);
                }
                
                // Faire apparaître nouvelle nourriture
                food_spawn(game->food, game->snake);
                
                // Vérifier passage de niveau
                game_check_level_up(game);
            }
            break;
            
        case GAME_STATE_LEVEL_TRANSITION:
            game->transition_timer += delta_time;
            
            if (game->transition_timer >= 2.0f) {
                game->state = GAME_STATE_PLAYING;
                game->transition_timer = 0.0f;
            }
            break;
            
        case GAME_STATE_MENU:
        case GAME_STATE_PAUSED:
        case GAME_STATE_GAME_OVER:
            // Pas de mise à jour dans ces états
            break;
    }
}

/* Dessiner le jeu */
void game_draw(Game* game, GraphicsContext* ctx) {
    // Dessiner la grille
    for (int x = 0; x < GRID_WIDTH; x++) {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            if ((x + y) % 2 == 0) {
                graphics_draw_rect_filled(ctx, 
                    x * CELL_SIZE, 
                    y * CELL_SIZE, 
                    CELL_SIZE, 
                    CELL_SIZE, 
                    COLOR_GRID_GREEN);
            }
        }
    }
    
    // Dessiner la nourriture
    if (game->state == GAME_STATE_PLAYING || game->state == GAME_STATE_PAUSED) {
        food_draw(game->food, ctx);
    }
    
    // Dessiner le serpent
    snake_draw(game->snake, ctx);
}

/* Réinitialiser le jeu */
void game_reset(Game* game) {
    game_init(game);
}

/* Mettre en pause */
void game_pause(Game* game) {
    if (game->state == GAME_STATE_PLAYING) {
        game->state = GAME_STATE_PAUSED;
    }
}

/* Reprendre */
void game_resume(Game* game) {
    if (game->state == GAME_STATE_PAUSED) {
        game->state = GAME_STATE_PLAYING;
    }
}

/* Game over */
void game_over(Game* game) {
    game->state = GAME_STATE_GAME_OVER;
    game->snake->is_alive = false;
    game_update_high_score(game);
}
