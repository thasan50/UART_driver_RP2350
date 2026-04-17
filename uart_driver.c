#include "uart_driver.h"
#include <stdio.h>

int main() {
    // Considered:
    // Control FIFOs, ON/OFF
    // Create registers
    // Transmit bytes

    // To consider: 
    // Receive bytes
    // Baud rate
    // GPIO pins

}
// transmit function, transmit one byte:
void UART_transmit_byte(UART_t *port, uint8_t byte) {
    while (port->UART_FR & (TXFF_MASK)) {}
    port->UART_DR = byte;
}
// Need to mask bits to get the bit value you want. This means performing basic boolean operations
void UART_transmit_bytes(UART_t *port, uint8_t * byte, int length) {
    if (byte == NULL) {
        return;
    }
    while (length > 0) { //Want to check flags for UART_FR, if okay to write
        while (port->UART_FR & (TXFF_MASK)) {}
        port->UART_DR = *byte;
        byte++;
        length -= 1;
    }
}
// Control FIFOs, turn them on or off
void UART_LCR_FEN(UART_t *port, bool enabled) {
    if (enabled) {
        port->UART_LCRH |= (FEN_MASK);
    }
    else {
        port->UART_LCRH &= (!FEN_MASK); 
    }
}

void UART_receive_byte() {

}

void UART_receive_bytes() {
    
}