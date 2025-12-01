#include "colors.h"
#include <math.h>

/* Définition de la palette de couleurs */
const Color COLOR_BG_DARK_GREEN        = {26, 77, 46, 255};
const Color COLOR_GRID_GREEN           = {45, 106, 79, 76};
const Color COLOR_BORDER_DARK          = {13, 40, 24, 255};
const Color COLOR_SNAKE_HEAD           = {118, 255, 3, 255};
const Color COLOR_SNAKE_BODY_LIGHT     = {76, 175, 80, 255};
const Color COLOR_SNAKE_BODY_MEDIUM    = {56, 142, 60, 255};
const Color COLOR_SNAKE_BODY_DARK      = {46, 125, 50, 255};
const Color COLOR_SNAKE_TAIL           = {46, 125, 50, 255};
const Color COLOR_FOOD_NORMAL          = {255, 23, 68, 255};
const Color COLOR_FOOD_BONUS           = {255, 193, 7, 255};
const Color COLOR_FOOD_MALUS           = {156, 39, 176, 255};
const Color COLOR_UI_TEXT              = {245, 245, 245, 255};
const Color COLOR_UI_SHADOW            = {26, 77, 46, 204};
const Color COLOR_PROGRESS_BAR         = {139, 195, 74, 255};
const Color COLOR_PROGRESS_BG          = {51, 105, 30, 255};
const Color COLOR_OBSTACLE             = {66, 66, 66, 255};

/* Interpolation linéaire entre deux couleurs */
Color color_lerp(Color a, Color b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    
    Color result;
    result.r = (uint8_t)(a.r + (b.r - a.r) * t);
    result.g = (uint8_t)(a.g + (b.g - a.g) * t);
    result.b = (uint8_t)(a.b + (b.b - a.b) * t);
    result.a = (uint8_t)(a.a + (b.a - a.a) * t);
    
    return result;
}

/* Créer une couleur avec un alpha différent */
Color color_with_alpha(Color c, uint8_t alpha) {
    Color result = c;
    result.a = alpha;
    return result;
}
