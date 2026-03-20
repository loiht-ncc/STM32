#ifndef UART_RING_H
#define UART_RING_H
#include <stdint.h>
void recv_ring(uint8_t data);
void uart_ring_init(void);
uint16_t uart_ring_available(void);
int uart_read_ring(uint8_t *data);

#endif 