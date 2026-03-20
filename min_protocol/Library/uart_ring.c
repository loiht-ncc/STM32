#include "uart_ring.h"
#include "ringbuffer.h"
#define RING_UART_LEN 64
static uint8_t ring_uart[RING_UART_LEN];
static circ_buff_t ring_buffer;

void recv_ring(uint8_t data)
{
	circ_buff_push(&ring_buffer, data);
}
uint16_t uart_ring_available()
{
	return ring_buff_available(&ring_buffer);
}
int uart_read_ring(uint8_t *data)
{
	return circ_buff_pop(&ring_buffer, data);
}
void uart_ring_init(void)
{
	circ_buff_init(&ring_buffer,ring_uart,RING_UART_LEN);
}
