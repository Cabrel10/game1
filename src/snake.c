#include "snake.h"
#include "config.h"
#include "colors.h"
#include <stdlib.h>
#include <stdio.h>

/* Créer un nouveau segment */
static SnakeSegment* segment_create(int x, int y) {
    SnakeSegment* seg = (SnakeSegment*)malloc(sizeof(SnakeSegment));
    if (!seg) return NULL;
    
    seg->pos.x = x;
    seg->pos.y = y;
    seg->next = NULL;
    
    return seg;
}

/* Créer un serpent */
Snake* snake_create(int start_x, int start_y, int initial_length) {
    Snake* snake = (Snake*)malloc(sizeof(Snake));
    if (!snake) return NULL;
    
    snake->head = segment_create(start_x, start_y);
    if (!snake->head) {
        free(snake);
        return NULL;
    }
    
    snake->tail = snake->head;
    snake->direction = DIR_RIGHT;
    snake->next_direction = DIR_RIGHT;
    snake->length = 1;
    snake->is_alive = true;
    snake->move_timer = 0.0f;
    snake->move_delay = INITIAL_SPEED / 1000.0f;
    
    // Ajouter les segments initiaux
    SnakeSegment* current = snake->head;
    for (int i = 1; i < initial_length; i++) {
        SnakeSegment* new_seg = segment_create(start_x - i, start_y);
        if (new_seg) {
            current->next = new_seg;
            current = new_seg;
            snake->tail = new_seg;
            snake->length++;
        }
    }
    
    return snake;
}

/* Détruire le serpent */
void snake_destroy(Snake* snake) {
    if (!snake) return;
    
    SnakeSegment* current = snake->head;
    while (current) {
        SnakeSegment* next = current->next;
        free(current);
        current = next;
    }
    
    free(snake);
}

/* Définir la direction */
void snake_set_direction(Snake* snake, Direction dir) {
    // Empêcher le demi-tour
    if ((snake->direction == DIR_UP && dir == DIR_DOWN) ||
        (snake->direction == DIR_DOWN && dir == DIR_UP) ||
        (snake->direction == DIR_LEFT && dir == DIR_RIGHT) ||
        (snake->direction == DIR_RIGHT && dir == DIR_LEFT)) {
        return;
    }
    
    snake->next_direction = dir;
}

/* Mettre à jour le serpent */
void snake_update(Snake* snake, float delta_time) {
    if (!snake->is_alive) return;
    
    snake->move_timer += delta_time;
    
    if (snake->move_timer >= snake->move_delay) {
        snake->move_timer = 0.0f;
        snake->direction = snake->next_direction;
        
        // Calculer la nouvelle position de la tête
        Position new_head_pos = snake->head->pos;
        
        switch (snake->direction) {
            case DIR_UP:    new_head_pos.y--; break;
            case DIR_DOWN:  new_head_pos.y++; break;
            case DIR_LEFT:  new_head_pos.x--; break;
            case DIR_RIGHT: new_head_pos.x++; break;
        }
        
        // Créer un nouveau segment pour la tête
        SnakeSegment* new_head = segment_create(new_head_pos.x, new_head_pos.y);
        if (!new_head) return;
        
        new_head->next = snake->head;
        snake->head = new_head;
        
        // Retirer le dernier segment (la queue) si pas de croissance
        SnakeSegment* current = snake->head;
        SnakeSegment* prev = NULL;
        
        while (current->next != NULL) {
            prev = current;
            current = current->next;
        }
        
        if (prev) {
            prev->next = NULL;
            free(current);
            snake->tail = prev;
        }
    }
}

/* Faire grandir le serpent */
void snake_grow(Snake* snake) {
    if (!snake->tail) return;
    
    // Ajouter un segment à la position actuelle de la queue
    SnakeSegment* new_tail = segment_create(snake->tail->pos.x, snake->tail->pos.y);
    if (!new_tail) return;
    
    snake->tail->next = new_tail;
    snake->tail = new_tail;
    snake->length++;
}

/* Vérifier collision avec soi-même */
bool snake_check_self_collision(Snake* snake) {
    if (!snake->head || !snake->head->next) return false;
    
    Position head_pos = snake->head->pos;
    SnakeSegment* current = snake->head->next;
    
    while (current) {
        if (current->pos.x == head_pos.x && current->pos.y == head_pos.y) {
            return true;
        }
        current = current->next;
    }
    
    return false;
}

/* Vérifier collision avec les murs */
bool snake_check_wall_collision(Snake* snake) {
    if (!snake->head) return false;
    
    Position head_pos = snake->head->pos;
    
    return (head_pos.x < 0 || head_pos.x >= GRID_WIDTH ||
            head_pos.y < 0 || head_pos.y >= GRID_HEIGHT);
}

/* Vérifier collision avec une position */
bool snake_check_position_collision(Snake* snake, Position pos) {
    SnakeSegment* current = snake->head;
    
    while (current) {
        if (current->pos.x == pos.x && current->pos.y == pos.y) {
            return true;
        }
        current = current->next;
    }
    
    return false;
}

/* Obtenir la position de la tête */
Position snake_get_head_position(Snake* snake) {
    if (snake->head) {
        return snake->head->pos;
    }
    Position invalid = {-1, -1};
    return invalid;
}

/* Réinitialiser le serpent */
void snake_reset(Snake* snake, int start_x, int start_y, int initial_length) {
    // Détruire tous les segments sauf le premier
    SnakeSegment* current = snake->head->next;
    while (current) {
        SnakeSegment* next = current->next;
        free(current);
        current = next;
    }
    
    // Réinitialiser la tête
    snake->head->pos.x = start_x;
    snake->head->pos.y = start_y;
    snake->head->next = NULL;
    snake->tail = snake->head;
    snake->length = 1;
    
    // Ajouter les segments initiaux
    SnakeSegment* seg = snake->head;
    for (int i = 1; i < initial_length; i++) {
        SnakeSegment* new_seg = segment_create(start_x - i, start_y);
        if (new_seg) {
            seg->next = new_seg;
            seg = new_seg;
            snake->tail = new_seg;
            snake->length++;
        }
    }
    
    snake->direction = DIR_RIGHT;
    snake->next_direction = DIR_RIGHT;
    snake->is_alive = true;
    snake->move_timer = 0.0f;
}

/* Définir la vitesse */
void snake_set_speed(Snake* snake, int speed_ms) {
    snake->move_delay = speed_ms / 1000.0f;
}

/* Dessiner le serpent */
void snake_draw(Snake* snake, GraphicsContext* ctx) {
    if (!snake->head) return;
    
    SnakeSegment* current = snake->head;
    int segment_index = 0;
    int total_segments = snake->length;
    
    while (current) {
        int screen_x = current->pos.x * CELL_SIZE;
        int screen_y = current->pos.y * CELL_SIZE;
        
        Color segment_color;
        
        // Dégradé de couleur selon la position
        if (segment_index == 0) {
            // Tête - vert lime brillant
            segment_color = COLOR_SNAKE_HEAD;
        } else {
            // Corps - dégradé
            float t = (float)segment_index / (float)total_segments;
            segment_color = color_lerp(COLOR_SNAKE_BODY_LIGHT, COLOR_SNAKE_TAIL, t);
        }
        
        // Dessiner le segment avec une petite marge
        graphics_draw_rect_filled(ctx, 
            screen_x + 1, 
            screen_y + 1, 
            CELL_SIZE - 2, 
            CELL_SIZE - 2, 
            segment_color);
        
        current = current->next;
        segment_index++;
    }
}
