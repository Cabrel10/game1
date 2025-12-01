#ifndef UI_H
#define UI_H

#include "graphics.h"
#include "game_logic.h"

/* Fonctions d'interface utilisateur */
void ui_draw_text(GraphicsContext* ctx, const char* text, int x, int y, int size, Color color);
void ui_draw_hud(GraphicsContext* ctx, Game* game);
void ui_draw_menu(GraphicsContext* ctx);
void ui_draw_pause(GraphicsContext* ctx);
void ui_draw_game_over(GraphicsContext* ctx, Game* game);
void ui_draw_level_transition(GraphicsContext* ctx, int level, float progress);

#endif // UI_H
