#include "timer.h"
#include <avr/pgmspace.h>

// be sure to enable interrupts globally with sei() somewhere
void initTimer(void) {
    remainingTime = 0;
    timerRunning = false;

    // Normal mode
    TCCR1A = 0;
    TCCR1B = 0;

    // initialize counter as 0 for no timer
    TCNT1 = 0;

    // Enable Timer1 overflow interrupt
    TIMSK1 |= (1 << TOIE1);

    // Prescaler = 1024
    TCCR1B |= (1 << CS12) | (1 << CS10);
}

void startTimer(int seconds) {
    remainingTimer = seconds;
    timerRunning = true;
    TCNT1 = 49911;
}

void stopTimer(void) {
    timerRunning = false;
}

int getRemainingTime(void) {
    return remainingTime;
}

ISR(TIMER1_OVF_vect) {
    if(!timerRunning) return;
    TCNT1 = 49911;
    --remainingTime;
    if(remainingTime <= 0) timerRunning = false;
}