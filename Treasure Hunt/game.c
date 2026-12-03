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

void movePlayer(Direction direction)
{
    if (game.state != PLAYING)
        return;

    uint8_t newRow = game.playerRow;
    uint8_t newCol = game.playerCol;

    switch (direction) {
        case DIR_UP:
            if (newRow > 0)
                newRow--;
            else
                return;
            break;

        case DIR_DOWN:
            newRow++;
            break;

        case DIR_LEFT:
            if (newCol > 0)
                newCol--;
            else
                return;
            break;

        case DIR_RIGHT:
            newCol++;
            break;

        default:
            return;
    }

    if (newRow >= MAZE_HEIGHT || newCol >= MAZE_WIDTH)
        return;

    if (isWall(newRow, newCol))
        return;

    game.playerRow = newRow;
    game.playerCol = newCol;
    game.moveCount++;

    if (checkWin())
        game.state = WIN;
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
