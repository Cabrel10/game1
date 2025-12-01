#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stdint.h>

/* Énumérations */
typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef enum {
    GAME_STATE_MENU,
    GAME_STATE_PLAYING,
    GAME_STATE_PAUSED,
    GAME_STATE_GAME_OVER,
    GAME_STATE_LEVEL_TRANSITION
} GameState;

typedef enum {
    FOOD_NORMAL,    // +10 points
    FOOD_BONUS,     // +25 points
    FOOD_MALUS      // -5 points
} FoodType;

/* Structures de position */
typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    float x;
    float y;
} PositionF;

/* Structures de couleur */
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} Color;

#endif // TYPES_H
