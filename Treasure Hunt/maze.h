#ifndef MAZE_H
#define MAZE_H

#include <stdint.h>
#include <avr/pgmspace.h>

#define MAZE_WIDTH 16
#define MAZE_HEIGHT 16
#define MAZE_BYTES_PER_ROW 2

#define START_ROW 1
#define START_COL 1

#define TREASURE_ROW 14
#define TREASURE_COL 14

extern const uint8_t maze_data[MAZE_HEIGHT][MAZE_BYTES_PER_ROW] PROGMEM;

uint8_t isWall(uint8_t row, uint8_t col);

#endif
