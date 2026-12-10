
#include "game.h"
#include "maze.h"

GameData game;

void resetGame(Difficulty difficulty)
{
    game.playerRow = START_ROW;
    game.playerCol = START_COL;
    game.moveCount = 0;
    game.state = MENU;
    game.difficulty = difficulty;
}

void startGame(void)
{
    game.playerRow = START_ROW;
    game.playerCol = START_COL;
    game.moveCount = 0;
    game.state = PLAYING;
}

uint8_t movePlayer(Direction direction)
{
    uint8_t newRow = game.playerRow;
    uint8_t newCol = game.playerCol;

    if (game.state != PLAYING)
        return 0;

    switch (direction) {
        case DIR_UP:
            if (newRow > 0)
                newRow--;
            else
                return 0;
            break;

        case DIR_DOWN:
            newRow++;
            break;

        case DIR_LEFT:
            if (newCol > 0)
                newCol--;
            else
                return 0;
            break;

        case DIR_RIGHT:
            newCol++;
            break;

        default:
            return 0;
    }

    if (newRow >= MAZE_HEIGHT || newCol >= MAZE_WIDTH)
        return 0;

    if (isWall(newRow, newCol))
        return 0;

    game.playerRow = newRow;
    game.playerCol = newCol;
    game.moveCount++;

    if (checkWin())
        game.state = WIN;

    return 1;
}

uint8_t checkWin(void)
{
    return (game.playerRow == TREASURE_ROW &&
            game.playerCol == TREASURE_COL);
}

void updateGame(void)
{
    if (game.state != PLAYING)
        return;

    if (checkWin())
        game.state = WIN;
}

void endGameLoss(void)
{
    if (game.state == PLAYING)
        game.state = LOSS;
}
