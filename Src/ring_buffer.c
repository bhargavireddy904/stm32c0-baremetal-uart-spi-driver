#include "ring_buffer.h"

void RingBuffer_Init(RingBuffer_t *rb) {
    rb->head = 0U;
    rb->tail = 0U;
}

bool RingBuffer_Put(RingBuffer_t *rb, uint8_t data) {
    uint16_t next_head = (rb->head + 1U) & RING_BUFFER_MASK;
    if (next_head == rb->tail) {
        return false; /* Buffer full */
    }
    rb->buffer[rb->head] = data;
    rb->head = next_head;
    return true;
}

bool RingBuffer_Get(RingBuffer_t *rb, uint8_t *data) {
    if (rb->head == rb->tail) {
        return false; /* Buffer empty */
    }
    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1U) & RING_BUFFER_MASK;
    return true;
}

bool RingBuffer_IsEmpty(const RingBuffer_t *rb) {
    return (rb->head == rb->tail);
}
