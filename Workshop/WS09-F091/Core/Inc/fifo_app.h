#ifndef FIFO_APP_H
#define FIFO_APP_H

#include <stdbool.h>
#include <stdint.h>
#include "GenericTypeDefs.h"

#define FIFO_OK         1
#define FIFO_EMPTY      0
#define FIFO_FULL       0
#define FIFO_ERR_PARAM (-2)
#define FIFO_ERR_INIT  (-3)

typedef struct
{
    int item_size;  /* bytes per copied item */
    int depth;      /* usable item capacity: all depth slots are usable */
    uint8_t *buf;   /* caller-owned storage, never allocated by the FIFO */
    int size;       /* total bytes: depth * item_size */
    volatile int head;  /* next write slot, 0 <= head < depth */
    volatile int tail;  /* next read slot, 0 <= tail < depth */
    volatile int count; /* 0 <= count <= depth */
} fifo_t;

/* Historical convention retained: false = success, true = error.
 * f must be zero-initialized before its first use. Init/reinit requires
 * quiescent producers/consumers. The caller guarantees buffer capacity
 * of at least depth * item_size bytes and the lifetime of both objects.
 * item buffers must not overlap the internal buffer/descriptor.
 */
U8 fifo_init(fifo_t *f, void *buffer, int depth, int item_size);
void fifo_deinit(fifo_t *f);
/* O(1): discard pending items, without zeroing storage bytes. */
void fifo_clear(fifo_t *f);
int fifo_write(fifo_t *f, const void *item);
int fifo_read(fifo_t *f, void *item);
/* Same bounded copy and critical section as the foreground operations. */
int fifo_write_from_isr(fifo_t *f, const void *item);
int fifo_read_from_isr(fifo_t *f, void *item);
/* Snapshots, not reservations. Zero also denotes an uninitialized FIFO. */
int fifo_get_counter(fifo_t *f);
int fifo_get_free(fifo_t *f);

#endif
