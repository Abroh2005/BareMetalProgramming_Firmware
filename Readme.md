# Bare-Metal AVR Drivers for ATmega328P

This repository contains bare-metal C device drivers for the ATmega328P microcontroller (Arduino UNO), developed without the use of standard Arduino library functions (like `pinMode()`, `digitalWrite()`, or `Serial.begin()`). 

The project is divided into two branches:
1. `GPIO_dev`: Contains the General Purpose Input/Output driver.
2. `UART_dev`: Contains the Universal Asynchronous Receiver-Transmitter driver.

---

## 1. GPIO Driver (`GPIO_dev` Branch)
**Objective:** Configure an output pin and toggle the onboard LED (Pin 13 / PB5) every 500 ms.

### Hardware Registers Used:
* **DDRB (Data Direction Register B):** Used to configure the direction of Port B pins. By setting bit 5 to `1` (`DDRB |= (1 << 5)`), PB5 is configured as an output.
* **PORTB (Port B Data Register):** Used to set the logic state of the pin. Using the bitwise XOR operator (`PORTB ^= (1 << 5)`), the state of the LED is flipped on every loop iteration.

### Delay Implementation:
Because standard `delay()` functions are prohibited, a custom busy-wait loop was implemented. The ATmega328P runs at 16 MHz. By utilizing an inline assembly `nop` (no-operation) instruction inside nested `for` loops, the CPU is forced to burn clock cycles to achieve a reasonably accurate 500 ms delay without compiler optimization removing the loop.

---

## 2. UART Driver (`UART_dev` Branch)
**Objective:** Initialize USART0 for 9600 baud (8-N-1 configuration) and transmit the string `"Hello from UART\r\n"` every 1000 ms.

### Baud Rate Calculation:
For a 16 MHz clock and a target baud rate of 9600, the USART Baud Rate Register (UBRR) value is calculated as:
`UBRR = (F_CPU / (16 * Baud)) - 1`
`UBRR = (16,000,000 / (16 * 9600)) - 1 = 103`
This 12-bit value is split and loaded into `UBRR0H` (0x00) and `UBRR0L` (0x67).

### Hardware Registers Used:
* **UCSR0B (USART Control and Status Register 0 B):** Bit 3 (`TXEN0`) is set to `1` to enable the transmitter.
* **UCSR0C (USART Control and Status Register 0 C):** Bits `UCSZ01` and `UCSZ00` are both set to `1` to configure the frame format to 8 data bits. Parity and stop bits are left at their default states (No parity, 1 stop bit).
* **UCSR0A (USART Control and Status Register 0 A):** The `UDRE0` (USART Data Register Empty) flag is polled. The driver waits in a `while` loop until this bit is `1`, ensuring the transmit buffer is ready for new data.
* **UDR0 (USART Data Register 0):** The actual byte to be transmitted is written to this register, which pushes it out to the TX pin.