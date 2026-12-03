#include "maze.h"
#include <avr/pgmspace.h>

const uint8_t maze_data[MAZE_HEIGHT][MAZE_BYTES_PER_ROW] PROGMEM = {
    {0xFF, 0xFF},
    {0xBB, 0x11},
    {0x8A, 0x75},
    {0xE2, 0xC5},
    {0xAA, 0x9D},
    {0xA8, 0x31},
    {0x8D, 0x85},
    {0xC1, 0x75},
    {0xDD, 0x07},
    {0xC5, 0xB5},
    {0x94, 0x21},
    {0xB7, 0x6D},
    {0xA1, 0x09},
    {0xBB, 0x7B},
    {0x92, 0x41},
    {0xFF, 0xFF}
};

uint8_t isWall(uint8_t row, uint8_t col)
{
    if (row >= MAZE_HEIGHT || col >= MAZE_WIDTH)
        return 1;

    uint8_t byteIndex = col / 8;
    uint8_t bitIndex = 7 - (col % 8);

    uint8_t value = pgm_read_byte(&maze_data[row][byteIndex]);

    return (value >> bitIndex) & 1;
}
