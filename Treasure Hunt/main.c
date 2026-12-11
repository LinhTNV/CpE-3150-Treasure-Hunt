
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <stdint.h>

#include "game.h"
#include "maze.h"
#include "hardware.h"
#include "display.h"
#include "timer.h"

static Difficulty selectedDifficulty = MEDIUM;

static uint16_t bestScores[3] = {
    UINT16_MAX, UINT16_MAX, UINT16_MAX
};

static uint8_t difficultyIndex(Difficulty difficulty)
{
    switch (difficulty)
    {
        case EASY: return 0;
        case MEDIUM: return 1;
        case HARD: return 2;
        default: return 1;
    }
}

static void selectDifficulty(void)
{
    displayDifficultyMenu();

    while (1)
    {
        switch (readSwitches())
        {
            case 1:
                selectedDifficulty = EASY;
                break;

            case 2:
                selectedDifficulty = MEDIUM;
                break;

            case 3:
                selectedDifficulty = HARD;
                break;

            case 4:
                return;

            default:
                continue;
        }

        resetGame(selectedDifficulty);
        displayDifficulty(selectedDifficulty);
        return;
    }
}

static void playGame(void)
{
    resetGame(selectedDifficulty);
    startGame();

    int lastTime = selectedDifficulty;

    displayMaze(&game, lastTime);
    startTimer(selectedDifficulty);

    while (game.state == PLAYING)
    {
        Direction direction = readJoystick();
        uint8_t moved = 0;
        int remaining;

        ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
        {
            remaining = getRemainingTime();

            if (remaining <= 0)
            {
                endGameLoss();
            }
            else if (direction != DIR_NONE)
            {
                moved = movePlayer(direction);

                if (game.state == WIN)
                    stopTimer();
            }
        }

        if (game.state != PLAYING)
            break;

        if (direction != DIR_NONE)
        {
            if (moved)
            {
                updateBuzzer(EVT_MOVE);
                remaining = getRemainingTime();
                displayMaze(&game, remaining);
                lastTime = remaining;
            }
            else
            {
                updateBuzzer(EVT_INVALID);
            }
        }

        remaining = getRemainingTime();

        if (remaining != lastTime)
        {
            displayTime(remaining);
            lastTime = remaining;
        }
    }

    stopTimer();

    if (game.state == WIN)
    {
        uint8_t index = difficultyIndex(game.difficulty);

        if (game.moveCount < bestScores[index])
            bestScores[index] = game.moveCount;

        displayMaze(&game, getRemainingTime());
        displayResult(&game);
        updateLED(EVT_WIN);
        updateBuzzer(EVT_WIN);
    }
    else if (game.state == LOSS)
    {
        displayResult(&game);
        updateLED(EVT_LOSS);
        updateBuzzer(EVT_LOSS);
    }

    resetGame(selectedDifficulty);
}

int main(void)
{
    initHardware();
    initDisplay();
    initTimer();

    resetGame(selectedDifficulty);

    sei();

    displayMenu();

    while (1)
    {
        switch (readSwitches())
        {
            case 1:
                playGame();
                displayMenu();
                break;

            case 2:
                displayInstructions();
                displayMenu();
                break;

            case 3:
                selectDifficulty();
                displayMenu();
                break;

            case 4:
                displayHighScore(bestScores);
                displayMenu();
                break;

            default:
                if (readJoystick() == DIR_LEFT)
                {
                    stopTimer();
                    displayExit();

                    while (readSwitches() != 1);

                    displayMenu();
                }
                break;
        }
    }
}
