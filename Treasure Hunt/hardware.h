#ifndef HARDWARE_H
#define HARDWARE_H

#include "game.h"

typedef enum { EVT_MOVE, EVT_INVALID, EVT_WIN, EVT_LOSS } HwEvent;

void      initHardware(void);
Direction readJoystick(void);
int       readSwitches(void);
void      updateLED(int event);
void      updateBuzzer(int event);

#endif