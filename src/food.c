#include "food.h"
#include "config.h"
#include "colors.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>

/* Créer une nourriture */
Food* food_create() {
    Food* food = (Food*)malloc(sizeof(Food));
    if (!food) return NULL;
    
    food->pos.x = 0;
    food->pos.y = 0;
    food->type = FOOD_NORMAL;
    food->animation_time = 0.0f;
    food->is_active = false;
    
    return food;
}

/* Détruire la nourriture */
void food_destroy(Food* food) {
    if (food) {
        free(food);
    }
}

/* Faire apparaître la nourriture */
void food_spawn(Food* food, Snake* snake) {
    static bool seeded = false;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = true;
    }
    
    // Choisir une position aléatoire qui n'est pas occupée par le serpent
    bool valid_position = false;
    int attempts = 0;
    const int max_attempts = 100;
    
    while (!valid_position && attempts < max_attempts) {
        food->pos.x = rand() % GRID_WIDTH;
        food->pos.y = rand() % GRID_HEIGHT;
        
        valid_position = !snake_check_position_collision(snake, food->pos);
        attempts++;
    }
    
    // Déterminer le type de nourriture (probabilités)
    int type_rand = rand() % 100;
    
    if (type_rand < 70) {
        food->type = FOOD_NORMAL;  // 70% normale
    } else if (type_rand < 90) {
        food->type = FOOD_BONUS;   // 20% bonus
    } else {
        food->type = FOOD_MALUS;   // 10% malus
    }
    
    food->animation_time = 0.0f;
    food->is_active = true;
}

/* Mettre à jour l'animation de la nourriture */
void food_update(Food* food, float delta_time) {
    if (!food->is_active) return;
    
    food->animation_time += delta_time;
}

/* Obtenir la couleur de la nourriture */
Color food_get_color(Food* food) {
    switch (food->type) {
        case FOOD_NORMAL: return COLOR_FOOD_NORMAL;
        case FOOD_BONUS:  return COLOR_FOOD_BONUS;
        case FOOD_MALUS:  return COLOR_FOOD_MALUS;
        default:          return COLOR_FOOD_NORMAL;
    }
}

/* Obtenir les points de la nourriture */
int food_get_points(Food* food) {
    switch (food->type) {
        case FOOD_NORMAL: return SCORE_FOOD_NORMAL;
        case FOOD_BONUS:  return SCORE_FOOD_BONUS;
        case FOOD_MALUS:  return SCORE_FOOD_MALUS;
        default:          return 0;
    }
}

/* Dessiner la nourriture */
void food_draw(Food* food, GraphicsContext* ctx) {
    if (!food->is_active) return;
    
    int screen_x = food->pos.x * CELL_SIZE;
    int screen_y = food->pos.y * CELL_SIZE;
    
    // Animation de pulsation
    float scale = 1.0f + 0.15f * sinf(food->animation_time * 3.0f);
    float alpha_mult = 0.85f + 0.15f * sinf(food->animation_time * 2.5f);
    
    int size = (int)(CELL_SIZE * scale);
    int offset = (CELL_SIZE - size) / 2;
    
    Color base_color = food_get_color(food);
    Color food_color = color_with_alpha(base_color, (uint8_t)(base_color.a * alpha_mult));
    
    // Dessiner la nourriture comme un cercle
    int center_x = screen_x + CELL_SIZE / 2;
    int center_y = screen_y + CELL_SIZE / 2;
    int radius = size / 2 - 2;
    
    graphics_draw_circle_filled(ctx, center_x, center_y, radius, food_color);
    
    // Effet de brillance (petit cercle blanc)
    if (food->type == FOOD_BONUS) {
        Color highlight = {255, 255, 255, 180};
        int highlight_radius = radius / 3;
        graphics_draw_circle_filled(ctx, 
            center_x - radius/3, 
            center_y - radius/3, 
            highlight_radius, 
            highlight);
    }
}
