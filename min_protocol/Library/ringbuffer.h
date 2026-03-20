#ifndef RING_BUFFER_H
#define RING_BUFFER_H
#include "stdint.h"

typedef struct
{
	uint8_t * buffer;
	uint16_t head; 
	uint16_t tail;
	uint16_t maxlen;
} circ_buff_t;
void circ_buff_init(circ_buff_t *c , uint8_t * buff, uint16_t len);
int8_t circ_buff_push(circ_buff_t *c, uint8_t data);
int8_t circ_buff_pop(circ_buff_t *c, uint8_t *data);
uint16_t ring_buff_available(circ_buff_t *c);
#endif 
