#include "uart_driver.h"
#include <stdio.h>

int main() {
    // To consider: Registers, RX and TX buffers, baud rate

}
// transmit function, transmit one byte:
void UART_transmit_byte(UART_t *port, uint8_t byte) 
{
    port->UART_DR = byte;
}
void UART_transmit_bytes(UART_t *port, uint8_t * byte) 
{
    while (*byte != NULL) {
        port->UART_DR = byte; //USART has a shift register to move stuff to, does UART have that?
        // Because otherwise I'm just overwriting my stuff over and over
    }
}
// Need to define registers somewhere