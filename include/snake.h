#ifndef SNAKE_H
#define SNAKE_H

#include "types.h"
#include "graphics.h"
#include <stdbool.h>

/* Structure d'un segment du serpent */
typedef struct SnakeSegment {
    Position pos;
    struct SnakeSegment* next;
} SnakeSegment;

/* Structure du serpent */
typedef struct {
    SnakeSegment* head;
    SnakeSegment* tail;
    Direction direction;
    Direction next_direction;
    int length;
    bool is_alive;
    float move_timer;
    float move_delay;
} Snake;

/* Fonctions de gestion du serpent */
Snake* snake_create(int start_x, int start_y, int initial_length);
void snake_destroy(Snake* snake);
void snake_update(Snake* snake, float delta_time);
void snake_draw(Snake* snake, GraphicsContext* ctx);
void snake_set_direction(Snake* snake, Direction dir);
void snake_grow(Snake* snake);
bool snake_check_self_collision(Snake* snake);
bool snake_check_wall_collision(Snake* snake);
bool snake_check_position_collision(Snake* snake, Position pos);
Position snake_get_head_position(Snake* snake);
void snake_reset(Snake* snake, int start_x, int start_y, int initial_length);
void snake_set_speed(Snake* snake, int speed_ms);

#endif // SNAKE_H
