#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include "graphics.h"
#include "game_logic.h"
#include "input.h"
#include "ui.h"
#include "colors.h"
#include "config.h"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    
    printf("=== Jeu du Serpent ===\n");
    printf("Initialisation...\n");
    
    // Initialiser le contexte graphique
    GraphicsContext graphics = {0};
    if (!graphics_init(&graphics)) {
        fprintf(stderr, "Erreur: Impossible d'initialiser le contexte graphique\n");
        return 1;
    }
    
    printf("Fenetre creee: %dx%d\n", WINDOW_WIDTH, WINDOW_HEIGHT);
    printf("Grille: %dx%d cellules de %dpx\n", GRID_WIDTH, GRID_HEIGHT, CELL_SIZE);
    
    // Créer le jeu
    Game* game = game_create();
    if (!game) {
        fprintf(stderr, "Erreur: Impossible de creer le jeu\n");
        graphics_cleanup(&graphics);
        return 1;
    }
    
    printf("Jeu initialise\n");
    printf("\n=== Commandes ===\n");
    printf("ESPACE: Commencer / Pause\n");
    printf("Fleches: Deplacer le serpent\n");
    printf("R: Rejouer (apres game over)\n");
    printf("ESC: Quitter\n");
    printf("\n=== Regles ===\n");
    printf("- Rouge: +%d points\n", SCORE_FOOD_NORMAL);
    printf("- Jaune: +%d points (bonus)\n", SCORE_FOOD_BONUS);
    printf("- Violet: %d points (malus)\n", SCORE_FOOD_MALUS);
    printf("- Nouveau niveau tous les %d points\n", POINTS_PER_LEVEL);
    printf("\nAppuyez sur ESPACE dans la fenetre pour commencer!\n");
    
    // Variables de temps
    Uint32 last_time = SDL_GetTicks();
    float delta_time = 0.0f;
    
    // Boucle de jeu principale
    while (!game->should_quit) {
        // Calculer le delta time
        Uint32 current_time = SDL_GetTicks();
        delta_time = (current_time - last_time) / 1000.0f;
        last_time = current_time;
        
        // Limiter le delta time pour éviter les gros sauts
        if (delta_time > 0.1f) delta_time = 0.1f;
        
        // Gérer les événements
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            input_handle_event(&event, game);
        }
        
        // Mettre à jour le jeu
        game_update(game, delta_time);
        
        // Rendu
        graphics_clear(&graphics, COLOR_BG_DARK_GREEN);
        
        switch (game->state) {
            case GAME_STATE_MENU:
                ui_draw_menu(&graphics);
                break;
                
            case GAME_STATE_PLAYING:
                game_draw(game, &graphics);
                ui_draw_hud(&graphics, game);
                break;
                
            case GAME_STATE_PAUSED:
                game_draw(game, &graphics);
                ui_draw_hud(&graphics, game);
                ui_draw_pause(&graphics);
                break;
                
            case GAME_STATE_GAME_OVER:
                game_draw(game, &graphics);
                ui_draw_game_over(&graphics, game);
                break;
                
            case GAME_STATE_LEVEL_TRANSITION:
                game_draw(game, &graphics);
                ui_draw_hud(&graphics, game);
                ui_draw_level_transition(&graphics, game->level, game->transition_timer / 2.0f);
                break;
        }
        
        graphics_present(&graphics);
        
        // Limiter le FPS
        SDL_Delay(1);
    }
    
    printf("\n=== Statistiques finales ===\n");
    printf("Score final: %d\n", game->score);
    printf("Meilleur score: %d\n", game->high_score);
    printf("Niveau atteint: %d\n", game->level);
    printf("Longueur du serpent: %d\n", game->snake->length);
    
    // Nettoyage
    game_destroy(game);
    graphics_cleanup(&graphics);
    
    printf("\nMerci d'avoir joue!\n");
    
    return 0;
}
