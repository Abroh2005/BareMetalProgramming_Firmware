/*
 * UART Bare-Metal Driver – ATmega328P
 * Task: Transmit "Hello from UART\r\n" every 1000 ms at 9600 baud (8-N-1)
 */

#define F_CPU      16000000UL              // 16 MHz crystal
#define BAUD       9600UL
#define UBRR_VAL   ((F_CPU / (16UL * BAUD)) - 1)  // Calculates to 103

/* UART Initialization */
void uart_init() {
    // 1. Set baud rate (split the 12-bit value into High and Low registers)
    UBRR0H = (uint8_t)(UBRR_VAL >> 8);    
    UBRR0L = (uint8_t)(UBRR_VAL);          

    // 2. Enable Transmitter (TXEN0 is bit 3 of UCSR0B)
    UCSR0B = (1 << 3);                    

    // 3. Set frame format to 8-N-1
    // UCSZ01 (bit 2) = 1, UCSZ00 (bit 1) = 1 -> 8 data bits
    UCSR0C = (1 << 2) | (1 << 1);          
}

/* Transmit One Byte */
void uart_transmit_byte(uint8_t data) {
    // Poll UDRE0 (bit 5 of UCSR0A) until it is 1 (buffer empty)
    while (!(UCSR0A & (1 << 5)));       
    UDR0 = data;   // Write byte to data register to send
}

/* Transmit Null-Terminated String */
void uart_print(const char* str) {
    while (*str) {                       
        uart_transmit_byte(*str++);      
    }
}

/* Busy-Wait Delay (1000ms) */
void delay_ms(uint16_t ms) {
    for (uint16_t i = 0; i < ms; i++) {
        for (volatile uint16_t j = 0; j < 1600; j++) {
            __asm__("nop");
        }
    }
}

/* Structural Entry Points */
void setup() {
    uart_init();                        // Configure USART0 at boot
}

void loop() {
    uart_print("Hello from UART\r\n");  // Transmit string
    delay_ms(1000);                     // Wait 1 second, then repeat
}