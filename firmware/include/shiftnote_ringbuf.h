#ifndef SHIFTNOTE_RINGBUF_H
#define SHIFTNOTE_RINGBUF_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    float *data;
    size_t capacity;
    size_t head;
    size_t count;
} shiftnote_ringbuf_t;

bool shiftnote_ringbuf_init(shiftnote_ringbuf_t *rb, float *storage, size_t capacity);
void shiftnote_ringbuf_push(shiftnote_ringbuf_t *rb, float value);
bool shiftnote_ringbuf_pop(shiftnote_ringbuf_t *rb, float *out);
size_t shiftnote_ringbuf_count(const shiftnote_ringbuf_t *rb);
bool shiftnote_ringbuf_is_full(const shiftnote_ringbuf_t *rb);

#endif /* SHIFTNOTE_RINGBUF_H */
