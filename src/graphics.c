#include "graphics.h"
#include <stdio.h>
#include <math.h>

/* Initialisation du contexte graphique */
bool graphics_init(GraphicsContext* ctx) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init: %s\n", SDL_GetError());
        return false;
    }
    
    ctx->window = SDL_CreateWindow(
        WINDOW_TITLE,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (!ctx->window) {
        fprintf(stderr, "Erreur création fenêtre: %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }
    
    ctx->renderer = SDL_CreateRenderer(
        ctx->window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    
    if (!ctx->renderer) {
        fprintf(stderr, "Erreur création renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(ctx->window);
        SDL_Quit();
        return false;
    }
    
    SDL_SetRenderDrawBlendMode(ctx->renderer, SDL_BLENDMODE_BLEND);
    ctx->is_initialized = true;
    
    return true;
}

/* Nettoyage du contexte graphique */
void graphics_cleanup(GraphicsContext* ctx) {
    if (ctx->renderer) {
        SDL_DestroyRenderer(ctx->renderer);
        ctx->renderer = NULL;
    }
    if (ctx->window) {
        SDL_DestroyWindow(ctx->window);
        ctx->window = NULL;
    }
    SDL_Quit();
    ctx->is_initialized = false;
}

/* Effacer l'écran */
void graphics_clear(GraphicsContext* ctx, Color color) {
    SDL_SetRenderDrawColor(ctx->renderer, color.r, color.g, color.b, color.a);
    SDL_RenderClear(ctx->renderer);
}

/* Présenter le rendu */
void graphics_present(GraphicsContext* ctx) {
    SDL_RenderPresent(ctx->renderer);
}

/* Définir la couleur de dessin */
void graphics_set_draw_color(GraphicsContext* ctx, Color color) {
    SDL_SetRenderDrawColor(ctx->renderer, color.r, color.g, color.b, color.a);
}

/* Dessiner un rectangle */
void graphics_draw_rect(GraphicsContext* ctx, int x, int y, int w, int h, Color color) {
    SDL_Rect rect = {x, y, w, h};
    graphics_set_draw_color(ctx, color);
    SDL_RenderDrawRect(ctx->renderer, &rect);
}

/* Dessiner un rectangle rempli */
void graphics_draw_rect_filled(GraphicsContext* ctx, int x, int y, int w, int h, Color color) {
    SDL_Rect rect = {x, y, w, h};
    graphics_set_draw_color(ctx, color);
    SDL_RenderFillRect(ctx->renderer, &rect);
}

/* Dessiner un cercle (algorithme de Bresenham) */
void graphics_draw_circle(GraphicsContext* ctx, int cx, int cy, int radius, Color color) {
    graphics_set_draw_color(ctx, color);
    
    int x = radius;
    int y = 0;
    int err = 0;
    
    while (x >= y) {
        SDL_RenderDrawPoint(ctx->renderer, cx + x, cy + y);
        SDL_RenderDrawPoint(ctx->renderer, cx + y, cy + x);
        SDL_RenderDrawPoint(ctx->renderer, cx - y, cy + x);
        SDL_RenderDrawPoint(ctx->renderer, cx - x, cy + y);
        SDL_RenderDrawPoint(ctx->renderer, cx - x, cy - y);
        SDL_RenderDrawPoint(ctx->renderer, cx - y, cy - x);
        SDL_RenderDrawPoint(ctx->renderer, cx + y, cy - x);
        SDL_RenderDrawPoint(ctx->renderer, cx + x, cy - y);
        
        if (err <= 0) {
            y += 1;
            err += 2*y + 1;
        }
        if (err > 0) {
            x -= 1;
            err -= 2*x + 1;
        }
    }
}

/* Dessiner un cercle rempli */
void graphics_draw_circle_filled(GraphicsContext* ctx, int cx, int cy, int radius, Color color) {
    graphics_set_draw_color(ctx, color);
    
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x*x + y*y <= radius*radius) {
                SDL_RenderDrawPoint(ctx->renderer, cx + x, cy + y);
            }
        }
    }
}

/* Dessiner une ligne */
void graphics_draw_line(GraphicsContext* ctx, int x1, int y1, int x2, int y2, Color color) {
    graphics_set_draw_color(ctx, color);
    SDL_RenderDrawLine(ctx->renderer, x1, y1, x2, y2);
}
