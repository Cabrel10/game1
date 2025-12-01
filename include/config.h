#ifndef CONFIG_H
#define CONFIG_H

/* Configuration de la fenêtre */
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_TITLE "Snake Game - Jeu du Serpent"

/* Configuration de la grille */
#define GRID_WIDTH 40
#define GRID_HEIGHT 30
#define CELL_SIZE (WINDOW_WIDTH / GRID_WIDTH)

/* Configuration du jeu */
#define INITIAL_SPEED 200        // ms par mouvement
#define MIN_SPEED 50             // Vitesse maximale
#define SPEED_DECREASE 10        // Décrémentation par niveau
#define POINTS_PER_LEVEL 20      // Points pour passer au niveau suivant
#define INITIAL_SNAKE_LENGTH 4   // Longueur initiale du serpent

/* Configuration des animations */
#define PARTICLE_COUNT 10
#define PARTICLE_LIFETIME 0.5f
#define TRAIL_COUNT 5

/* Configuration des scores */
#define SCORE_FOOD_NORMAL 10
#define SCORE_FOOD_BONUS 25
#define SCORE_FOOD_MALUS -5

/* Configuration du FPS */
#define TARGET_FPS 60
#define FRAME_TIME (1000.0 / TARGET_FPS)

#endif // CONFIG_H
