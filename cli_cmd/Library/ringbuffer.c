#include "ringbuffer.h"
int8_t circ_buff_push(circ_buff_t *c, uint8_t data)
{
		uint16_t next;

    next = c->head + 1;  // next is where head will point to after this write.
    if (next >= c->maxlen)
        next = 0;

    if (next == c->tail)  // if the head + 1 == tail, circular buffer is full
        return -1;

    c->buffer[c->head] = data;  // Load data and then move
    c->head = next;             // head to next data offset.
    return 0;  // return success to indicate successful push.
}
int8_t circ_buff_pop(circ_buff_t *c, uint8_t *data)
{
		uint16_t next;

    if (c->head == c->tail)  // if the head == tail, we don't have any data
        return -1;

    next = c->tail + 1;  // next is where tail will point to after this read.
    if(next >= c->maxlen)
        next = 0;

    *data = c->buffer[c->tail];  // Read data and then move
    c->tail = next;              // tail to next offset.
    return 0;  // return success to indicate successful push.
}
uint16_t ring_buff_available(circ_buff_t *c)
{
	if (c->head  >= c->tail)
	{
		return c->head  - c->tail;
	}else 
	{
		return c->maxlen - c->tail + c->head;
	}
}
void circ_buff_init(circ_buff_t *c , uint8_t * buff, uint16_t len)
{
	c->buffer = buff;
	c->head = 0;
	c->tail = 0;
	c->maxlen = len;
}