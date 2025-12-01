#include "ui.h"
#include "config.h"
#include "colors.h"
#include <stdio.h>
#include <string.h>

/* Fonction simple pour dessiner du texte en mode bitmap (sans SDL_ttf) */
void ui_draw_text(GraphicsContext* ctx, const char* text, int x, int y, int size, Color color) {
    // Version simplifiée sans police de caractères
    // On dessine juste un rectangle pour simuler du texte
    int text_width = strlen(text) * size;
    int text_height = size;
    
    // Ombre
    Color shadow = COLOR_UI_SHADOW;
    graphics_draw_rect_filled(ctx, x + 2, y + 2, text_width, text_height, shadow);
    
    // Texte (simulé par un rectangle)
    graphics_draw_rect_filled(ctx, x, y, text_width, text_height, color);
}

/* Dessiner le HUD (affichage tête haute) */
void ui_draw_hud(GraphicsContext* ctx, Game* game) {
    char buffer[64];
    
    // Score en haut à gauche
    snprintf(buffer, sizeof(buffer), "Score: %d", game->score);
    ui_draw_text(ctx, buffer, 10, 10, 12, COLOR_UI_TEXT);
    
    // Niveau en haut au centre
    snprintf(buffer, sizeof(buffer), "Niveau: %d", game->level);
    ui_draw_text(ctx, buffer, WINDOW_WIDTH/2 - 60, 10, 12, COLOR_UI_TEXT);
    
    // Meilleur score en haut à droite
    snprintf(buffer, sizeof(buffer), "Best: %d", game->high_score);
    ui_draw_text(ctx, buffer, WINDOW_WIDTH - 120, 10, 12, COLOR_UI_TEXT);
    
    // Barre de progression vers le prochain niveau
    int required_score = game->level * POINTS_PER_LEVEL;
    int prev_level_score = (game->level - 1) * POINTS_PER_LEVEL;
    float progress = (float)(game->score - prev_level_score) / (float)(required_score - prev_level_score);
    if (progress > 1.0f) progress = 1.0f;
    if (progress < 0.0f) progress = 0.0f;
    
    int bar_width = 200;
    int bar_height = 15;
    int bar_x = WINDOW_WIDTH/2 - bar_width/2;
    int bar_y = 35;
    
    // Fond de la barre
    graphics_draw_rect_filled(ctx, bar_x, bar_y, bar_width, bar_height, COLOR_PROGRESS_BG);
    
    // Barre de progression
    int fill_width = (int)(bar_width * progress);
    graphics_draw_rect_filled(ctx, bar_x, bar_y, fill_width, bar_height, COLOR_PROGRESS_BAR);
    
    // Bordure
    graphics_draw_rect(ctx, bar_x, bar_y, bar_width, bar_height, COLOR_UI_TEXT);
}

/* Dessiner le menu principal */
void ui_draw_menu(GraphicsContext* ctx) {
    // Titre
    ui_draw_text(ctx, "JEU DU SERPENT", WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 - 60, 20, COLOR_SNAKE_HEAD);
    
    // Instructions
    ui_draw_text(ctx, "Appuyez sur ESPACE pour commencer", WINDOW_WIDTH/2 - 180, WINDOW_HEIGHT/2, 10, COLOR_UI_TEXT);
    ui_draw_text(ctx, "Fleches: Directions", WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 + 40, 10, COLOR_UI_TEXT);
    ui_draw_text(ctx, "ESPACE: Pause", WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2 + 60, 10, COLOR_UI_TEXT);
    ui_draw_text(ctx, "ESC: Quitter", WINDOW_WIDTH/2 - 70, WINDOW_HEIGHT/2 + 80, 10, COLOR_UI_TEXT);
}

/* Dessiner l'écran de pause */
void ui_draw_pause(GraphicsContext* ctx) {
    // Fond semi-transparent
    Color overlay = {0, 0, 0, 128};
    graphics_draw_rect_filled(ctx, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, overlay);
    
    // Texte PAUSE
    ui_draw_text(ctx, "PAUSE", WINDOW_WIDTH/2 - 50, WINDOW_HEIGHT/2 - 20, 20, COLOR_SNAKE_HEAD);
    ui_draw_text(ctx, "Appuyez sur ESPACE pour continuer", WINDOW_WIDTH/2 - 180, WINDOW_HEIGHT/2 + 30, 10, COLOR_UI_TEXT);
}

/* Dessiner l'écran de game over */
void ui_draw_game_over(GraphicsContext* ctx, Game* game) {
    // Fond semi-transparent
    Color overlay = {0, 0, 0, 180};
    graphics_draw_rect_filled(ctx, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, overlay);
    
    char buffer[64];
    
    // GAME OVER
    ui_draw_text(ctx, "GAME OVER", WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2 - 60, 20, COLOR_FOOD_NORMAL);
    
    // Score final
    snprintf(buffer, sizeof(buffer), "Score: %d", game->score);
    ui_draw_text(ctx, buffer, WINDOW_WIDTH/2 - 60, WINDOW_HEIGHT/2, 15, COLOR_UI_TEXT);
    
    // Meilleur score
    snprintf(buffer, sizeof(buffer), "Meilleur: %d", game->high_score);
    ui_draw_text(ctx, buffer, WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2 + 30, 12, COLOR_FOOD_BONUS);
    
    // Niveau atteint
    snprintf(buffer, sizeof(buffer), "Niveau atteint: %d", game->level);
    ui_draw_text(ctx, buffer, WINDOW_WIDTH/2 - 100, WINDOW_HEIGHT/2 + 60, 12, COLOR_UI_TEXT);
    
    // Instructions
    ui_draw_text(ctx, "R: Rejouer", WINDOW_WIDTH/2 - 60, WINDOW_HEIGHT/2 + 100, 10, COLOR_UI_TEXT);
    ui_draw_text(ctx, "ESC: Quitter", WINDOW_WIDTH/2 - 70, WINDOW_HEIGHT/2 + 120, 10, COLOR_UI_TEXT);
}

/* Dessiner la transition de niveau */
void ui_draw_level_transition(GraphicsContext* ctx, int level, float progress) {
    // Effet de flash
    float alpha = 1.0f - progress / 2.0f;
    if (alpha < 0.0f) alpha = 0.0f;
    
    Color flash = color_with_alpha(COLOR_SNAKE_HEAD, (uint8_t)(alpha * 128));
    graphics_draw_rect_filled(ctx, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, flash);
    
    // Texte de niveau
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "NIVEAU %d", level);
    
    // Effet de zoom
    float scale = 1.0f + (1.0f - progress) * 0.5f;
    int size = (int)(20 * scale);
    
    ui_draw_text(ctx, buffer, WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2 - 20, size, COLOR_SNAKE_HEAD);
}
