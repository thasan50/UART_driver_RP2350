#include "uart_driver.h"
#include <stdio.h>

#define BUF_SIZE 1024 // size of receive_buf in bytes
uint8_t receive_buf[BUF_SIZE]; // holds the received data
uint32_t receive_buf_index = 0; // indexes receive_buf
uint32_t read_index = 0;

int main() {
    // Considered:
    // Control FIFOs, ON/OFF
    // UART, RX, TX enable disable
    // Create registers
    // Transmit bytes
    // Receive bytes
    // Flush RX and TX

    // To consider: 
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
        port->UART_LCRH |= FEN_MASK;
    }
    else {
        port->UART_LCRH &= ~FEN_MASK; 
    }
}

void UART_receive_byte(UART_t *port) {
    while (port->UART_FR & (RXFE_MASK)) {}
    
    receive_buf[receive_buf_index] = port->UART_DR;
    receive_buf_index = (receive_buf_index + 1) % BUF_SIZE;
}

void UART_receive_bytes(UART_t *port, uint32_t length) {
    while (length--) {
        // Wait until RX FIFO is NOT empty
        while (port->UART_FR & RXFE_MASK) {}

        receive_buf[receive_buf_index] = port->UART_DR;
        receive_buf_index = (receive_buf_index + 1) % BUF_SIZE;
    }
}

void UART_enable(UART_t *port) {
    port->UART_CR |= (UART_EN_MASK | TXE_MASK | RXE_MASK);
}

void UART_disable(UART_t *port) {
    while (port->UART_FR & BUSY_MASK) {}
    port->UART_CR &= ~(UART_EN_MASK | TXE_MASK | RXE_MASK);
}

void UART_flush_rx(UART_t *port) {
    while (!(port->UART_FR & RXFE_MASK)) {
        (void)port->UART_DR; 
    }
    port->UART_RSR = 0;
}

void UART_flush_tx(UART_t *port) {
    while (port->UART_FR & BUSY_MASK) {}
}