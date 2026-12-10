#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include "hardware.h"

#define X_CH          0
#define Y_CH          1

#define SW_PIN        PINA
#define SW_PORT       PORTA
#define SW_DDR        DDRA
#define SW_SHIFT      4
#define SW_ACTIVE_LOW 1

#define LED_PORT      PORTB
#define LED_DDR       DDRB
#define LED_ACTIVE_LOW 1

#define BUZ_PORT      PORTD
#define BUZ_DDR       DDRD
#define BUZ_BIT       7
#define BUZ_PASSIVE   1

#define CENTER  512
#define TRIGGER 250
#define RELEASE 100

#if F_CPU > 8000000UL
#define ADC_PRESCALE ((1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0))
#else
#define ADC_PRESCALE ((1<<ADPS2) | (1<<ADPS1))
#endif

static void setLEDs(uint8_t mask)
{
#if LED_ACTIVE_LOW
    mask = ~mask;
#endif
    LED_PORT = (LED_PORT & 0xF0) | (mask & 0x0F);
}

static void waitMs(uint16_t ms)
{
    while (ms--) _delay_ms(1);
}

static void beep(uint16_t halfUs, uint16_t ms)
{
#if BUZ_PASSIVE
    uint32_t toggles = (uint32_t)ms * 1000 / halfUs;
    while (toggles--) {
        BUZ_PORT ^= (1 << BUZ_BIT);
        for (uint16_t t = 0; t < halfUs; t += 10) _delay_us(10);
    }
#else
    (void)halfUs;
    BUZ_PORT |= (1 << BUZ_BIT);
    waitMs(ms);
#endif
    BUZ_PORT &= ~(1 << BUZ_BIT);
}

void initHardware(void)
{
    DDRA  &= ~((1 << X_CH) | (1 << Y_CH));
    PORTA &= ~((1 << X_CH) | (1 << Y_CH));

    SW_DDR &= ~(0x0F << SW_SHIFT);
#if SW_ACTIVE_LOW
    SW_PORT |= (0x0F << SW_SHIFT);
#endif

    LED_DDR |= 0x0F;
    setLEDs(0);

    BUZ_DDR  |= (1 << BUZ_BIT);
    BUZ_PORT &= ~(1 << BUZ_BIT);

    ADMUX  = (1 << REFS0);
    ADCSRA = (1 << ADEN) | ADC_PRESCALE;
}

static uint16_t readADC(uint8_t ch)
{
    ADMUX = (1 << REFS0) | ch;
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

Direction readJoystick(void)
{
    static uint8_t armed = 1;
    int x = (int)readADC(X_CH) - CENTER;
    int y = (int)readADC(Y_CH) - CENTER;

    if (abs(x) < RELEASE && abs(y) < RELEASE) { armed = 1; return DIR_NONE; }
    if (!armed || (abs(x) < TRIGGER && abs(y) < TRIGGER)) return DIR_NONE;

    armed = 0;
    if (abs(x) > abs(y)) return (x > 0) ? DIR_RIGHT : DIR_LEFT;
    return (y > 0) ? DIR_UP : DIR_DOWN;
}

static uint8_t rawSwitches(void)
{
    uint8_t v = SW_PIN;
#if SW_ACTIVE_LOW
    v = ~v;
#endif
    return (v >> SW_SHIFT) & 0x0F;
}

int readSwitches(void)
{
    static uint8_t last = 0;
    uint8_t now = rawSwitches();

    if (now == last) return 0;
    _delay_ms(20);
    now = rawSwitches();

    uint8_t pressed = now & ~last;
    last = now;
    for (uint8_t i = 0; i < 4; i++)
        if (pressed & (1 << i)) return i + 1;
    return 0;
}

void updateLED(int event)
{
    if (event == EVT_WIN) {
        for (uint8_t i = 0; i < 4; i++) {
            setLEDs(1 << i);
            waitMs(200);
        }
    } else if (event == EVT_LOSS) {
        for (uint8_t i = 0; i < 3; i++) {
            setLEDs(0x0F);
            waitMs(250);
            setLEDs(0);
            waitMs(250);
        }
    }
    setLEDs(0);
}

void updateBuzzer(int event)
{
    switch (event) {
    case EVT_MOVE:    beep(250, 50);   break;
    case EVT_INVALID: beep(1000, 150); break;
    case EVT_WIN:
        for (uint8_t i = 0; i < 3; i++) {
            beep(250, 100);
            waitMs(100);
        }
        break;
    case EVT_LOSS:    beep(1000, 1000); break;
    }
}