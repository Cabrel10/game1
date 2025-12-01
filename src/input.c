#include "input.h"

/* Gérer les touches du jeu */
void input_handle_game_keys(SDL_Event* event, Game* game) {
    if (event->type != SDL_KEYDOWN) return;
    
    switch (event->key.keysym.sym) {
        case SDLK_UP:
            snake_set_direction(game->snake, DIR_UP);
            break;
        case SDLK_DOWN:
            snake_set_direction(game->snake, DIR_DOWN);
            break;
        case SDLK_LEFT:
            snake_set_direction(game->snake, DIR_LEFT);
            break;
        case SDLK_RIGHT:
            snake_set_direction(game->snake, DIR_RIGHT);
            break;
        case SDLK_SPACE:
            if (game->state == GAME_STATE_PLAYING) {
                game_pause(game);
            } else if (game->state == GAME_STATE_PAUSED) {
                game_resume(game);
            }
            break;
        case SDLK_ESCAPE:
            game->should_quit = true;
            break;
    }
}

/* Gérer les touches du menu */
void input_handle_menu_keys(SDL_Event* event, Game* game) {
    if (event->type != SDL_KEYDOWN) return;
    
    switch (event->key.keysym.sym) {
        case SDLK_SPACE:
            if (game->state == GAME_STATE_MENU) {
                game_init(game);
            }
            break;
        case SDLK_ESCAPE:
            game->should_quit = true;
            break;
    }
}

/* Gérer les événements */
void input_handle_event(SDL_Event* event, Game* game) {
    if (event->type == SDL_QUIT) {
        game->should_quit = true;
        return;
    }
    
    switch (game->state) {
        case GAME_STATE_MENU:
            input_handle_menu_keys(event, game);
            break;
            
        case GAME_STATE_PLAYING:
        case GAME_STATE_PAUSED:
            input_handle_game_keys(event, game);
            break;
            
        case GAME_STATE_GAME_OVER:
            if (event->type == SDL_KEYDOWN) {
                if (event->key.keysym.sym == SDLK_r) {
                    game_reset(game);
                } else if (event->key.keysym.sym == SDLK_ESCAPE) {
                    game->should_quit = true;
                }
            }
            break;
            
        case GAME_STATE_LEVEL_TRANSITION:
            // Pas d'input pendant la transition
            break;
    }
}
