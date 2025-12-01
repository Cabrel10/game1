#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>
#include "game_logic.h"

/* Gestion des entrées clavier */
void input_handle_event(SDL_Event* event, Game* game);
void input_handle_game_keys(SDL_Event* event, Game* game);
void input_handle_menu_keys(SDL_Event* event, Game* game);

#endif // INPUT_H
