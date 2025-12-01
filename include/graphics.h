#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL2/SDL.h>
#include "types.h"
#include "config.h"

/* Structure du contexte graphique */
typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool is_initialized;
} GraphicsContext;

/* Initialisation et nettoyage */
bool graphics_init(GraphicsContext* ctx);
void graphics_cleanup(GraphicsContext* ctx);

/* Fonctions de rendu */
void graphics_clear(GraphicsContext* ctx, Color color);
void graphics_present(GraphicsContext* ctx);

/* Primitives de dessin */
void graphics_draw_rect(GraphicsContext* ctx, int x, int y, int w, int h, Color color);
void graphics_draw_rect_filled(GraphicsContext* ctx, int x, int y, int w, int h, Color color);
void graphics_draw_circle(GraphicsContext* ctx, int cx, int cy, int radius, Color color);
void graphics_draw_circle_filled(GraphicsContext* ctx, int cx, int cy, int radius, Color color);
void graphics_draw_line(GraphicsContext* ctx, int x1, int y1, int x2, int y2, Color color);

/* Utilitaires */
void graphics_set_draw_color(GraphicsContext* ctx, Color color);

#endif // GRAPHICS_H
