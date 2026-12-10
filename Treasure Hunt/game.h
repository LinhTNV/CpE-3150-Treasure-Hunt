
#ifndef GAME_H
#define GAME_H

#include <stdint.h>

typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef enum {
    MENU,
    PLAYING,
    WIN,
    LOSS
} GameState;

typedef enum {
    EASY = 90,
    MEDIUM = 60,
    HARD = 30
} Difficulty;

typedef struct {
    uint8_t playerRow;
    uint8_t playerCol;
    uint16_t moveCount;
    GameState state;
    Difficulty difficulty;
} GameData;

extern GameData game;

void resetGame(Difficulty difficulty);
void startGame(void);
uint8_t movePlayer(Direction direction);
void updateGame(void);
void endGameLoss(void);
uint8_t checkWin(void);

#endif
