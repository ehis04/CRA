#include "shiftnote_ringbuf.h"

bool shiftnote_ringbuf_init(shiftnote_ringbuf_t *rb, float *storage, size_t capacity) {
    if (rb == NULL || storage == NULL || capacity == 0U) {
        return false;
    }
    rb->data = storage;
    rb->capacity = capacity;
    rb->head = 0U;
    rb->count = 0U;
    return true;
}

void shiftnote_ringbuf_push(shiftnote_ringbuf_t *rb, float value) {
    if (rb == NULL || rb->data == NULL || rb->capacity == 0U) {
        return;
    }
    size_t write_idx = (rb->head + rb->count) % rb->capacity;
    rb->data[write_idx] = value;
    if (rb->count == rb->capacity) {
        rb->head = (rb->head + 1U) % rb->capacity;
    } else {
        rb->count++;
    }
}

bool shiftnote_ringbuf_pop(shiftnote_ringbuf_t *rb, float *out) {
    if (rb == NULL || rb->data == NULL || rb->count == 0U || out == NULL) {
        return false;
    }
    *out = rb->data[rb->head];
    rb->head = (rb->head + 1U) % rb->capacity;
    rb->count--;
    return true;
}

size_t shiftnote_ringbuf_count(const shiftnote_ringbuf_t *rb) {
    if (rb == NULL) {
        return 0U;
    }
    return rb->count;
}

bool shiftnote_ringbuf_is_full(const shiftnote_ringbuf_t *rb) {
    if (rb == NULL || rb->capacity == 0U) {
        return false;
    }
    return rb->count == rb->capacity;
}
