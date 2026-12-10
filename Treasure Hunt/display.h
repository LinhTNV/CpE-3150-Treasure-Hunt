
#ifndef DISPLAY_H
#define DISPLAY_H

#include "game.h"
#include <stdint.h>

void initDisplay(void);
void displayMenu(void);
void displayInstructions(void);
void displayDifficulty(Difficulty difficulty);
void displayMaze(const GameData *data, int remainingSeconds);
void displayResult(const GameData *data);

#endif
