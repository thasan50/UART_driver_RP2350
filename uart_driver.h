#ifndef UART_DRIVER_H
#define UART_DRIVER_H
#include <stdio.h>
#include <stdint.h>

typedef struct {
    volatile uint32_t UART_DR; // data register, 0x000
    volatile uint32_t UART_RSR; // receive status register, 0x004
    volatile uint32_t UART_FR; // flag register
    volatile uint32_t UART_ILPR; // IrDA Low power counter register
    volatile uint32_t UART_IBRD; // integer baud rate divisor
    volatile uint32_t UART_FBRD; // fractional baud rate divisor
    volatile uint32_t UART_LCRH; // Line control register
    volatile uint32_t UART_CR; // Control register
    // I don't need to work with interrupts just yet
    // volatile uint32_t UART_IFLS; // Interrupt FIFO level select register 
    // volatile uint32_t UART_IMSC; // Interrupt Mask set/clear register
    // volatile uint32_t UART_RIS; // Raw interrupt status register
    // volatile uint32_t UART_MIS; // Masked interrupt status register
    // volatile uint32_t UART_ICR; // Interrupt clear register
    volatile uint32_t UART_DMACR; // DMA Control register
    // Peripheral and cell registers, I don't think they're needed just yet?
    // volatile uint32_t UART_PERIPHID0; // UART Perpipheral registers 0-3
    // volatile uint32_t UART_PERIPHID1;
    // volatile uint32_t UART_PERIPHID2;
    // volatile uint32_t UART_PERIPHID3;
    // volatile uint32_t UART_PCELLID0; //UART cell registers, what is PCELL?
    // volatile uint32_t UART_PCELLID1;
    // volatile uint32_t UART_PCELLID2;
    // volatile uint32_t UART_PCELLID3;
} UART_t;
#endif