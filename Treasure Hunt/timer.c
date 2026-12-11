
#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <stdbool.h>

static volatile int remainingTime = 0;
static volatile bool timerRunning = false;

void initTimer(void)
{
    remainingTime = 0;
    timerRunning = false;

    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;

    TIFR1 = (1 << TOV1);
    TIMSK1 |= (1 << TOIE1);
}

void startTimer(int seconds)
{
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        TCCR1B = 0;

        remainingTime = (seconds > 0) ? seconds : 0;
        timerRunning = (remainingTime > 0);

        TCNT1 = 49911;
        TIFR1 = (1 << TOV1);

        if (timerRunning)
            TCCR1B = (1 << CS12) | (1 << CS10);
    }
}

void stopTimer(void)
{
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        timerRunning = false;
        TCCR1B = 0;
        TIFR1 = (1 << TOV1);
    }
}

int getRemainingTime(void)
{
    int time;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        time = remainingTime;
    }

    return time;
}

ISR(TIMER1_OVF_vect)
{
    if (!timerRunning)
        return;

    TCNT1 = 49911;

    if (remainingTime > 0)
        remainingTime--;

    if (remainingTime == 0)
    {
        timerRunning = false;
        TCCR1B = 0;
    }
}
