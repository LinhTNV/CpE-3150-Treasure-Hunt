#define F_CPU 16000000UL

#include <avr/interrupt.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "util/delay.h"


/*
 * Pin configuration:
 * Port D is 8 bit data bus
 * PB0 is register select (0 is command, 1 is data)
 * PB1 is read / write (0 is write, 1 is read)
 * PB2 is enable (setting enables output)
 */

// sends command or data to controller
void send(int data, bool isData) {
    PORTB &= 0b11111000; // write command mode
    if(isData) {
        PORTB |= 0b00000001; // data mode
    }

    DDRD = 0xFF; // write mode
    DDRB |= 0x04; // ensures enable is output, as it can be input or output
    PORTD = data; // write the command

    PORTB |= 1 << 2; // set enable
    _delay_us(1); // wait at least 450 ns
    PORTB &= 0b11111000; // clear enable

    // delay for command or data transmission.
    if(!isData && (data == 0x01 || data == 0x02)) {
        _delay_ms(2); // 0x01 and 0x02 commands take longer
    } else {
        _delay_us(200); // normal delay
    }
    PORTD = 0; // clear data pins, just in case
}


// print a string to the display
void print(char *str) {
    while (*str != '\0') {
        send(*str, true);
        str++;
    }
}


// initialize the display
void init() {
    DDRB |= 0x07; // control pins are output
    DDRD = 0xFF; // data pins are output

    _delay_ms(50); // wait in case controller hasn't started

    send(0x38, false); // 2 line 5x7, 8 bit data bus
    send(0x0C, false); // display on, cursor off
    send(0x01, false); // clear display
}

