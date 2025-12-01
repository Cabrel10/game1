#ifndef COLORS_H
#define COLORS_H

#include "types.h"

/* Palette de couleurs du jeu */
extern const Color COLOR_BG_DARK_GREEN;        // Fond principal
extern const Color COLOR_GRID_GREEN;           // Grille de jeu
extern const Color COLOR_BORDER_DARK;          // Bordures
extern const Color COLOR_SNAKE_HEAD;           // Tête du serpent
extern const Color COLOR_SNAKE_BODY_LIGHT;     // Corps clair
extern const Color COLOR_SNAKE_BODY_MEDIUM;    // Corps moyen
extern const Color COLOR_SNAKE_BODY_DARK;      // Corps foncé
extern const Color COLOR_SNAKE_TAIL;           // Queue
extern const Color COLOR_FOOD_NORMAL;          // Nourriture normale
extern const Color COLOR_FOOD_BONUS;           // Nourriture bonus
extern const Color COLOR_FOOD_MALUS;           // Nourriture malus
extern const Color COLOR_UI_TEXT;              // Texte UI
extern const Color COLOR_UI_SHADOW;            // Ombre texte
extern const Color COLOR_PROGRESS_BAR;         // Barre de progression
extern const Color COLOR_PROGRESS_BG;          // Fond barre
extern const Color COLOR_OBSTACLE;             // Obstacles

/* Fonctions utilitaires */
Color color_lerp(Color a, Color b, float t);
Color color_with_alpha(Color c, uint8_t alpha);

#endif // COLORS_H
