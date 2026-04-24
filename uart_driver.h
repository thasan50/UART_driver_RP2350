#ifndef UART_DRIVER_H
#define UART_DRIVER_H
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    // Specific details of these registers, like flags, are on RP2350 datasheet 972-983
    volatile uint32_t UART_DR; // data register, 0x000
    volatile uint32_t UART_RSR; // receive status register, 0x004
    volatile uint32_t RESERVEDD0[4]; // Apparently there's reserved space on datasheet, need to add or screws alignment
    volatile uint32_t UART_FR; // flag register
    volatile uint32_t UART_ILPR; // IrDA Low power counter register
    volatile uint32_t UART_IBRD; // integer baud rate divisor
    volatile uint32_t UART_FBRD; // fractional baud rate divisor
    volatile uint32_t UART_LCRH; // Line control register
    volatile uint32_t UART_CR; // Control register
    // I don't need to work with interrupts just yet
    volatile uint32_t UART_IFLS; // Interrupt FIFO level select register 
    volatile uint32_t UART_IMSC; // Interrupt Mask set/clear register
    volatile uint32_t UART_RIS; // Raw interrupt status register
    volatile uint32_t UART_MIS; // Masked interrupt status register
    volatile uint32_t UART_ICR; // Interrupt clear register
    volatile uint32_t UART_DMACR; // DMA Control register
    // Peripheral and cell registers, I don't think they're needed just yet?
    volatile uint32_t UART_PERIPHID0; // UART Perpipheral registers 0-3
    volatile uint32_t UART_PERIPHID1;
    volatile uint32_t UART_PERIPHID2;
    volatile uint32_t UART_PERIPHID3;
    volatile uint32_t UART_PCELLID0; //UART cell registers, what is PCELL?
    volatile uint32_t UART_PCELLID1;
    volatile uint32_t UART_PCELLID2;
    volatile uint32_t UART_PCELLID3;
} UART_t;

#define TXFF_MASK (1 << 5)
#define RXFE_MASK (1 << 4)
#define BUSY_MASK (1 << 3)
#define FEN_MASK (1 << 4)
#define UART_EN_MASK (1 << 0)
#define TXE_MASK (1 << 8)
#define RXE_MASK (1 << 9)

void UART_transmit_byte(UART_t *port, uint8_t byte);
void UART_transmit_bytes(UART_t *port, uint8_t * byte, int length);
void UART_receive_byte(UART_t *port);
void UART_receive_bytes(UART_t *port, uint32_t length);
void UART_LCR_FEN(UART_t *port, bool enabled);
void UART_enable(UART_t *port);
void UART_disable(UART_t *port);
void UART_init(UART_t *port, uint32_t baud, uint32_t sys_clk);
bool UART_available(void);   // data in buffer?
uint8_t UART_read(void);     // get next byte
void UART_flush_rx(UART_t *port);
void UART_flush_tx(UART_t *port);
void UART_configure_pins(void);

#endif