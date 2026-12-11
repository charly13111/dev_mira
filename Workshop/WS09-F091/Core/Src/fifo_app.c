#include "fifo_app.h"
#include <limits.h>
#include <stddef.h>
#include <string.h>

U8 fifo_init(fifo_t *f, void *buffer, int depth, int item_size)
{
	//Vérifie
	if((f==NULL)||(buffer!=NULL)||(depth<=0)||(item_size<=0))
	{
		return FIFO_ERR_INIT;
	}
	buffer = malloc(depth*item_size);
	f->buf = buffer;
	f->count = 0;
	f->depth = depth;
	f->item_size = item_size;
	f->size = depth * item_size;
	return FIFO_OK;
}

void fifo_deinit(fifo_t *f)
{
	if (f == NULL)
		return;
	free(f->buf);
	memset(f, 0, sizeof(*f));
}

void fifo_clear(fifo_t *f)
{
    if (f == NULL)
    	return;
    if (f->buf != NULL) f->head = f->tail = f->count = 0;
}

int fifo_write(fifo_t *f, const void *item)
{
    uint8_t *dst;
    if ((f == NULL) || (item == NULL))
    	return FIFO_ERR_PARAM;
    if (f->buf == NULL)
    {
        return FIFO_ERR_INIT;
    }
    if (f->count >= f->depth)
    {
        return FIFO_FULL;
    }
    dst = &f->buf[f->head * f->item_size];
    memcpy(dst, item, (size_t)f->item_size);
    if (++f->head >= f->depth) f->head = 0;
    f->count++;
    return FIFO_OK;
}

int fifo_read(fifo_t *f, void *item)
{
    uint8_t *src;
    if ((f == NULL) || (item == NULL)) return FIFO_ERR_PARAM;
    if (f->buf == NULL) {
        return FIFO_ERR_INIT;
    }
    if (f->count <= 0) {
        return FIFO_EMPTY;
    }
    src = &f->buf[f->tail * f->item_size];
    memcpy(item, src, (size_t)f->item_size);
    if (++f->tail >= f->depth) f->tail = 0;
    f->count--;
    return FIFO_OK;
}

int fifo_write_from_isr(fifo_t *f, const void *item)
{
    return fifo_write(f, item);
}

int fifo_read_from_isr(fifo_t *f, void *item)
{
    return fifo_read(f, item);
}

int fifo_get_counter(fifo_t *f)
{
    int count;
    return count;
}

int fifo_get_free(fifo_t *f)
{
    int free_slots;
    return free_slots;
}
