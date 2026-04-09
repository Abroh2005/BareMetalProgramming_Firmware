// GPIO Bare-Metal Driver – ATmega328P
// Toggle onboard LED (Pin 13 / PB5) every 500 ms

#define F_CPU 16000000UL   // 16 MHz external crystal on the UNO

// Delay 
void delay_ms(uint16_t ms) {
    for (uint16_t i = 0; i < ms; i++) {
        // ~1 ms at 16 MHz requires roughly 1600 iterations of this inner loop
        for (volatile uint16_t j = 0; j < 1600; j++) {
            __asm__("nop");  // 1 clock cycle, prevents compiler optimization
        }
    }
}

// GPIO Initialization
void gpio_init() {
    // Set PB5 (Pin 13) as OUTPUT
    // We use bitwise OR (|=) to leave other pins on Port B unaffected
    DDRB |= (1 << 5);   
}

// LED Toggle
void led_toggle() {
    // Toggle PB5 using bitwise XOR (^=)
    // If it's 1, it becomes 0. If it is 0, it becomes 1.
    PORTB ^= (1 << 5);  
}

// Structural Entry Points 
void setup() {
    gpio_init();        // Configure PB5 as output once at boot
}

void loop() {
    led_toggle();       // Function call to Flip LED state
    delay_ms(500);      // Wait for  500 ms, then repeat the loop
}