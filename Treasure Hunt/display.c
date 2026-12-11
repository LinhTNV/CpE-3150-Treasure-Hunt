
/*******************************************************************************

| PROJ: Final Project

| DESC: Displays current game state over UART

| AUTH: Connor Meng

| INFO: CpE3150, Fall 2026

*******************************************************************************/

#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdint.h>
#include "display.h"
#include "maze.h"

#define UART_BAUD 9600UL
#define UART_UBRR ((F_CPU / (16UL * UART_BAUD)) - 1)

static void UART_init(void)
{
    UBRR1H = (uint8_t)(UART_UBRR >> 8);
    UBRR1L = (uint8_t)UART_UBRR;

    UCSR1A = 0;
    UCSR1B = (1 << RXEN1) | (1 << TXEN1);
    UCSR1C = (1 << UCSZ11) | (1 << UCSZ10);
}

static void UART_write(char data)
{
    while (!(UCSR1A & (1 << UDRE1)));
    UDR1 = data;
}

static void UART_print(const char *str)
{
    while (*str)
    {
        if (*str == '\n')
            UART_write('\r');

        UART_write(*str++);
    }
}

static void UART_printNumber(uint16_t number)
{
    char digits[6];
    uint8_t i = 0;

    if (number == 0)
    {
        UART_write('0');
        return;
    }

    while (number > 0)
    {
        digits[i++] = '0' + (number % 10);
        number /= 10;
    }

    while (i > 0)
        UART_write(digits[--i]);
}

void initDisplay(void)
{
    UART_init();
    UART_print("\nTreasure Hunt Ready!\n");
}

void displayMenu(void)
{
    UART_print("\n===== TREASURE HUNT =====\n");
    UART_print("1. Start Game\n");
    UART_print("2. Instructions\n");
    UART_print("3. Difficulty\n");
    UART_print("4. High Score / Best Result\n");
    UART_print("5. Exit - Joystick LEFT\n");
    UART_print("Use switches 1-4 to select an option.\n");
}

void displayInstructions(void)
{
    UART_print("\n===== INSTRUCTIONS =====\n");
    UART_print("Use the joystick to move.\n");
    UART_print("Reach T before the timer reaches zero.\n");
    UART_print("Do not move into walls (#).\n");
    UART_print("Valid moves increase the move counter.\n");
    UART_print("Invalid moves do not increase the counter.\n");
}

void displayDifficulty(Difficulty difficulty)
{
    UART_print("\nSelected difficulty: ");

    switch (difficulty)
    {
        case EASY:
            UART_print("Easy - 90 seconds\n");
            break;

        case MEDIUM:
            UART_print("Medium - 60 seconds\n");
            break;

        case HARD:
            UART_print("Hard - 30 seconds\n");
            break;

        default:
            UART_print("Unknown\n");
            break;
    }
}

void displayMaze(const GameData *data, int remainingSeconds)
{
    uint8_t row;
    uint8_t col;

    UART_print("\nDifficulty: ");

    switch (data->difficulty)
    {
        case EASY:
            UART_print("Easy\n");
            break;

        case MEDIUM:
            UART_print("Medium\n");
            break;

        case HARD:
            UART_print("Hard\n");
            break;

        default:
            UART_print("Unknown\n");
            break;
    }

    UART_print("Time remaining: ");
    UART_printNumber((uint16_t)remainingSeconds);
    UART_print(" seconds\n");

    UART_print("Moves: ");
    UART_printNumber(data->moveCount);
    UART_print("\n\n");

    for (row = 0; row < MAZE_HEIGHT; row++)
    {
        for (col = 0; col < MAZE_WIDTH; col++)
        {
            if (row == data->playerRow &&
                col == data->playerCol)
            {
                UART_write('P');
            }
            else if (row == TREASURE_ROW &&
                     col == TREASURE_COL)
            {
                UART_write('T');
            }
            else if (isWall(row, col))
            {
                UART_write('#');
            }
            else
            {
                UART_write('.');
            }

            UART_write(' ');
        }

        UART_print("\n");
    }

    UART_print("\nUse the joystick to move.\n");
}

void displayResult(const GameData *data)
{
    UART_print("\n===== GAME OVER =====\n");

    if (data->state == WIN)
    {
        UART_print("YOU WIN! You found the treasure!\n");
    }
    else if (data->state == LOSS)
    {
        UART_print("TIME'S UP! You lost.\n");
    }

    UART_print("Total moves: ");
    UART_printNumber(data->moveCount);
    UART_print("\n");
}

void displayDifficultyMenu(void)
{
    UART_print("\n===== DIFFICULTY =====\n");
    UART_print("1. Easy - 90 seconds\n");
    UART_print("2. Medium - 60 seconds\n");
    UART_print("3. Hard - 30 seconds\n");
    UART_print("4. Return\n");
}

void displayTime(int remainingSeconds)
{
    UART_print("Time remaining: ");
    UART_printNumber((uint16_t)remainingSeconds);
    UART_print(" seconds\n");
}

void displayHighScore(const uint16_t scores[3])
{
    const char *names[] = {
        "Easy", "Medium", "Hard"
    };

    UART_print("\n===== HIGH SCORES =====\n");

    for (uint8_t i = 0; i < 3; i++)
    {
        UART_print(names[i]);
        UART_print(": ");

        if (scores[i] == UINT16_MAX)
        {
            UART_print("No record\n");
        }
        else
        {
            UART_printNumber(scores[i]);
            UART_print(" moves\n");
        }
    }
}

void displayExit(void)
{
    UART_print("\nThanks for playing!\n");
    UART_print("Press switch 1 to return.\n");
}

