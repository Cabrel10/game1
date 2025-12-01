#ifndef FOOD_H
#define FOOD_H

#include "types.h"
#include "graphics.h"
#include "snake.h"

/* Structure de la nourriture */
typedef struct {
    Position pos;
    FoodType type;
    float animation_time;
    bool is_active;
} Food;

/* Fonctions de gestion de la nourriture */
Food* food_create();
void food_destroy(Food* food);
void food_spawn(Food* food, Snake* snake);
void food_update(Food* food, float delta_time);
void food_draw(Food* food, GraphicsContext* ctx);
int food_get_points(Food* food);
Color food_get_color(Food* food);

#endif // FOOD_H
