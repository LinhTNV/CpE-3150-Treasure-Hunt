
/*******************************************************************************

| PROJ: Final Project

| DESC: Displays current game state over UART

| AUTH: Connor Meng

| INFO: CpE3150, Fall 2026

*******************************************************************************/

/*******************************************************************************

| Constants

*******************************************************************************/

#define F_CPU 16000000UL

/*******************************************************************************

| Includes

*******************************************************************************/

#include <avr/io.h>
#include <stdbool.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <string.h>

/*******************************************************************************

| Global Variables

*******************************************************************************/

static volatile unsigned char rx_buffer = 0;

static volatile unsigned char rx_ready = 0;

static volatile unsigned char tx_data = 0;

static volatile unsigned char tx_busy = 0;


/*******************************************************************************

| Function Prototypes

*******************************************************************************/


void UART_init(void);

unsigned char UART_read(unsigned char *data);

void UART_write(unsigned char data);



/*******************************************************************************

| UART Functions

*******************************************************************************/


// Initializes USART1 for 9600 baud, 8 data bits, 1 stop bit, and no parity
void UART_init(void) {
	DDRD &= ~(1 << 2);
	DDRD |= (1 << 3);
	
	// Set baud rate
	UBRR1H = 0;
	UBRR1L = 103;
	
	// Set data frame properties (size to 8-bits, 1 stop bit, no parity)
	UCSR1C = (1 << UCSZ1) | (1 << UCSZ0);
	
	// Enable transmit and receive
	UCSR1B = (1 << RXEN) | (1 << TXEN);
	
	// Enable interrupts
	UCSR1B |= (1 << RXCIE) | (1 << TXCIE);
	sei();
}


// Reads from UART safely and returns 1 if data was read, 0 if no data to read
unsigned char UART_read(unsigned char *data) {
	unsigned char status;
	cli();
	
	// Check if there's data present in the UART buffer.
	// Note: DO NOT read the buffer directly! This will clear the buffer!
	status = rx_ready;

	// read data
	if(status) {
		*data = rx_buffer;
		rx_ready = 0;
	}
	
	sei();	
	return status;
}

// Writes a char to UART safely by waiting for the buffer to clear
void UART_write(unsigned char data) {
	// Wait for transmit buffer to become clear
	while(tx_busy);

	// Copy data into global buffer variable
	tx_data = data;
	
	// set transmit busy and clear transmit complete
	tx_busy = 1;
	UCSR1A = (1 << TXC);
	
	// Enable the data register empty interrupt.
	// Note: This triggers the ISR to begin transmitting the data
	UCSR1B |= (1 << UDRIE);
}

// Send a string over UART one character at a time
void UART_print(const char *str) {
    while (*str != '\0') {
        UART_write(*str);
        str++;
    }
}

/*******************************************************************************

|  LCD Functions

*******************************************************************************/


// sends command or data to controller using 4 bit data
void LCD_send(char data, bool isData) {
	DDRB |= 0x04; // ensures enable is output, as it can be input or output

	
	PORTB &= 0b11111000; // write command mode
	if(isData) {
		PORTB |= 0b00000001; // switch to data mode
	}
	

	DDRD |= 0xF0; // write mode
	PORTD = (PORTD & 0x0F) | (data & 0xF0); // write the high nibble

	PORTB |= 1 << 2; // set enable
	_delay_us(1); // wait at least 450 ns
	PORTB &= ~(1 << 2); // clear enable
	
	_delay_us(100); // wait before sending low nibble
		
	PORTD = (PORTD & 0x0F) | ((data & 0x0F) << 4);
	
	PORTB |= 1 << 2; // set enable
	_delay_us(1); // wait at least 450 ns
	PORTB &= ~(1 << 2); // clear enable

	// delay for command or data transmission.
	if(!isData && (data == 0x01 || data == 0x02)) {
		_delay_ms(2); // 0x01 and 0x02 commands take longer
		} else {
		_delay_us(100); // normal delay
	}
	PORTD &= 0x0F; // clear data pins, just in case
}

// initialize the display with a 4 bit data bus
void LCD_init() {
	DDRB |= 0x07; // control pins are output
	DDRD |= 0xF0; // data pins are output

	_delay_ms(50); // wait in case controller hasn't started

	LCD_send(0x33, false);
	LCD_send(0x32, false);
	LCD_send(0x28, false);
	LCD_send(0x0C, false);
	LCD_send(0x01, false);
	LCD_send(0x80, false);
}

// Print string to lcd
void LCD_print(const char *str) {
    while (*str != '\0') {
        LCD_send(*str, true);
        str++;
    }
}

/*******************************************************************************

| Interrupt Service Routines

*******************************************************************************/


// Detects when UART data is received and copies into global buffer variable
ISR(USART1_RX_vect) {
	// Copy UART buffer into global variable
	// Note: This clears the UART buffer!
	rx_buffer = UDR1;
	
	// Set data received flag
	rx_ready = 1;
}

// Clears the transmit flag when data is finished transmitting
ISR(USART1_TX_vect) {
	// Clear the global transmit flag
	tx_busy = 0;
}

// Transmits over UART data in the global transmit buffer variable
ISR(USART1_UDRE_vect) {
	// Copy data into USART buffer
	UDR1 = tx_data;

	// Disable the data register empty interrupt to prevent race conditions
	UCSR1B &= ~(1 << UDRIE);
}

/*******************************************************************************

| Other Functions

*******************************************************************************/

/*
 * Returns which button was pressed according to this format:
 * 0 1 2
 * 3   4
 * 5 6 7
 *
 * Returns -1 when exactly 1 button is not pressed
 */
int getInput() {
    unsigned int buttons = 0xFF;
    for(int i = 0; i < 15; i++) {
        buttons &= PINA;
        _delay_ms(5);
    }
    buttons ^= 0xFF;
    for(int i = 0; i < 8; i++) {
        if(buttons & 1 << i) {
            return i;
        }
    }
    return -1;
}

/*******************************************************************************

| Game Functions

*******************************************************************************/

void initDisplay(void) {
    UART_init();
}

void displayMenu(void) {
    UART_print("Welcome to Treasure Hunt\n");
    UART_print("Button Layout:\n");
    UART_print("0 1 2\n");
    UART_print("3 4 5\n"); // 4 can't do anything, but don't tell the user.
    UART_print("6 7 8\n");
    
    UART_print("\nPress 0 to start the game, 1 for instructions, ");
    UART_print("2 to set the difficulty, 3 to see the high score, or 4 to exit.\n");
    while(1) {
        int input = getInput();

        switch(input) {
            case 0:
                // start game
                break;
            case 1:
                displayInstructions();
                break;
            case 2:
                displayDifficulty();
                break;
            case 3:
                int highScore = 0; // replace this with global high score variable later.
                char* tmp;
                UART_print("High Score: ");
                sprintf(tmp, "%d", highScore);
                UART_print(tmp);
                UART_write('\n');
                break;
            case 4:
                return; // not sure what exiting like this will do
        }
    }
}

void displayInstructions(void) {
    UART_print("Use the joystick to move the character and solve the maze.\n");
}

void displayDifficulty(void) {
    UART_print("Press 0 for easy, 1 for medium, 2 for hard, ");
    UART_print("or 3 to confirm the difficulty\n");

    while(1) {
        int input = getInput();

        // TODO: actually set game difficulty, couldn't find a global variable
        switch(input) {
            case 0:
                UART_print("Difficulty: Easy\n");
                break;
            case 1:
                UART_print("Difficulty: Medium\n");
                break;
            case 2:
                UART_print("Difficulty: Hard\n");
                break;
            case 3:
                return;
        }
    }
}


// delete for final version
int main(void) {
	// Initialize LCD
	LCD_init();
	LCD_print("Text from UART:");
	LCD_send(0xC0, false); // go to second line to write the chars recieved
	
	// Configure buttons as input with pull-up resistors
	DDRA = 0x00;
	PORTA = 0xFF;
	
	// Initialize UART
	UART_init();

    UART_print("Chars from Simon board:\n");

	while (1) {
		// Print UART data to LCD
		unsigned char tmp;
		if(UART_read(&tmp)) {
			LCD_send(tmp, true);
		}
		
		// send corresponding char for button presses
		char arr[] = {'!','`','>','%'};
		int input = getInput();
		if(input >= 0 && input < 4) {
			UART_write(arr[input]);
			_delay_ms(250);
		}
	}
}
