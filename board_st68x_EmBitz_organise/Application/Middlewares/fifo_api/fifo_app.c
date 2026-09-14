#include "fifo_app.h"
#include "error_api.h"
#include <string.h>
#if FIFO_IMPL == FIFO_IMPL_MUTEX
#include <stdlib.h>
#endif

static bool fifo_params_valid(fifo_t *f, int depth, int item_size)
{
    return (f != NULL) && (depth > 0) && (item_size > 0);
}

#if FIFO_IMPL == FIFO_IMPL_BAREMETAL
static int fifo_bm_write(fifo_t *f, const void *item)
{
    fifo_irq_state_t irq_state;
    U8 *dst;
    if ((f == NULL) || (item == NULL)) return FIFO_ERR_PARAM;
    if (f->buf == NULL) return FIFO_ERR_INIT;
    FIFO_CRITICAL_ENTER(irq_state);
    if (f->count >= f->depth) {
        FIFO_CRITICAL_EXIT(irq_state);
        return FIFO_FULL;
    }
    dst = &f->buf[f->head * f->item_size];
    memcpy(dst, item, (size_t)f->item_size);
    if (++f->head >= f->depth) f->head = 0;
    f->count++;
    FIFO_CRITICAL_EXIT(irq_state);
    return FIFO_OK;
}

static int fifo_bm_read(fifo_t *f, void *item)
{
    fifo_irq_state_t irq_state;
    U8 *src;
    if ((f == NULL) || (item == NULL)) return FIFO_ERR_PARAM;
    if (f->buf == NULL) return FIFO_ERR_INIT;
    FIFO_CRITICAL_ENTER(irq_state);
    if (f->count <= 0) {
        FIFO_CRITICAL_EXIT(irq_state);
        return FIFO_EMPTY;
    }
    src = &f->buf[f->tail * f->item_size];
    memcpy(item, src, (size_t)f->item_size);
    if (++f->tail >= f->depth) f->tail = 0;
    f->count--;
    FIFO_CRITICAL_EXIT(irq_state);
    return FIFO_OK;
}
#endif

bool fifo_init(fifo_t *f, void *buffer, int depth, int item_size)
{
    if (!fifo_params_valid(f, depth, item_size)) return true;
    memset(f, 0, sizeof(*f));
    f->depth = depth;
    f->item_size = item_size;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    (void)buffer;
    f->queue = xQueueCreate((UBaseType_t)depth, (UBaseType_t)item_size);
    if (f->queue == NULL) return true;
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    f->size = depth * item_size;
    if (buffer != NULL) f->buf = (U8 *)buffer;
    else {
        f->buf = (U8 *)malloc((size_t)f->size);
        if (f->buf == NULL) return true;
        f->buffer_allocated = true;
    }
    memset(f->buf, 0, (size_t)f->size);
    f->mutex = xSemaphoreCreateMutex();
    if (f->mutex == NULL) {
        if (f->buffer_allocated) free(f->buf);
        memset(f, 0, sizeof(*f));
        return true;
    }
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    if ((buffer == NULL) || (depth > (2147483647 / item_size))) {
        memset(f, 0, sizeof(*f));
        return true;
    }
    f->buf = (U8 *)buffer;
    f->size = depth * item_size;
    memset(f->buf, 0, (size_t)f->size);
#endif
    return false;
}

void fifo_deinit(fifo_t *f)
{
    if (f == NULL) return;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    if (f->queue != NULL) vQueueDelete(f->queue);
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    if (f->mutex != NULL) vSemaphoreDelete(f->mutex);
    if (f->buffer_allocated && (f->buf != NULL)) free(f->buf);
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    fifo_irq_state_t irq_state;
    FIFO_CRITICAL_ENTER(irq_state);
    memset(f, 0, sizeof(*f));
    FIFO_CRITICAL_EXIT(irq_state);
    return;
#endif
    memset(f, 0, sizeof(*f));
}

void fifo_clear(fifo_t *f)
{
    if (f == NULL) return;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    if (f->queue != NULL) xQueueReset(f->queue);
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    if ((f->mutex == NULL) || (f->buf == NULL)) return;
    if (xSemaphoreTake(f->mutex, pdMS_TO_TICKS(FIFO_MUTEX_TIMEOUT_MS)) != pdTRUE) return;
    memset(f->buf, 0, (size_t)f->size);
    f->head = f->tail = f->count = 0;
    xSemaphoreGive(f->mutex);
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    fifo_irq_state_t irq_state;
    if (f->buf == NULL) return;
    FIFO_CRITICAL_ENTER(irq_state);
    memset(f->buf, 0, (size_t)f->size);
    f->head = f->tail = f->count = 0;
    FIFO_CRITICAL_EXIT(irq_state);
#endif
}

int fifo_write(fifo_t *f, const void *item)
{
    if ((f == NULL) || (item == NULL)) return FIFO_ERR_PARAM;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    if (f->queue == NULL) return FIFO_ERR_INIT;
    return (xQueueSend(f->queue, item, pdMS_TO_TICKS(FIFO_QUEUE_TIMEOUT_MS)) == pdPASS) ? FIFO_OK : FIFO_ERR_TIMEOUT;
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    U8 *dst;
    if ((f->buf == NULL) || (f->mutex == NULL)) return FIFO_ERR_INIT;
    if (xSemaphoreTake(f->mutex, pdMS_TO_TICKS(FIFO_MUTEX_TIMEOUT_MS)) != pdTRUE) return FIFO_ERR_TIMEOUT;
    if (f->count >= f->depth) { xSemaphoreGive(f->mutex); return FIFO_FULL; }
    dst = &f->buf[f->head * f->item_size];
    memcpy(dst, item, (size_t)f->item_size);
    if (++f->head >= f->depth) f->head = 0;
    f->count++;
    xSemaphoreGive(f->mutex);
    return FIFO_OK;
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    return fifo_bm_write(f, item);
#endif
}

int fifo_read(fifo_t *f, void *item)
{
    if ((f == NULL) || (item == NULL)) return FIFO_ERR_PARAM;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    if (f->queue == NULL) return FIFO_ERR_INIT;
    return (xQueueReceive(f->queue, item, 0) == pdPASS) ? FIFO_OK : FIFO_EMPTY;
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    U8 *src;
    if ((f->buf == NULL) || (f->mutex == NULL)) return FIFO_ERR_INIT;
    if (xSemaphoreTake(f->mutex, pdMS_TO_TICKS(FIFO_MUTEX_TIMEOUT_MS)) != pdTRUE) return FIFO_ERR_TIMEOUT;
    if (f->count <= 0) { xSemaphoreGive(f->mutex); return FIFO_EMPTY; }
    src = &f->buf[f->tail * f->item_size];
    memcpy(item, src, (size_t)f->item_size);
    if (++f->tail >= f->depth) f->tail = 0;
    f->count--;
    xSemaphoreGive(f->mutex);
    return FIFO_OK;
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    return fifo_bm_read(f, item);
#endif
}

int fifo_write_from_isr(fifo_t *f, const void *item)
{
    if ((f == NULL) || (item == NULL)) return FIFO_ERR_PARAM;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    BaseType_t woken = pdFALSE, result;
    if (f->queue == NULL) return FIFO_ERR_INIT;
    result = xQueueSendFromISR(f->queue, item, &woken);
    if (woken == pdTRUE) portYIELD_FROM_ISR(woken);
    return (result == pdPASS) ? FIFO_OK : FIFO_FULL;
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    return FIFO_ERR_ISR_NOT_SUPPORTED;
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    return fifo_bm_write(f, item);
#endif
}

int fifo_read_from_isr(fifo_t *f, void *item)
{
    if ((f == NULL) || (item == NULL)) return FIFO_ERR_PARAM;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    BaseType_t woken = pdFALSE, result;
    if (f->queue == NULL) return FIFO_ERR_INIT;
    result = xQueueReceiveFromISR(f->queue, item, &woken);
    if (woken == pdTRUE) portYIELD_FROM_ISR(woken);
    return (result == pdPASS) ? FIFO_OK : FIFO_EMPTY;
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    return FIFO_ERR_ISR_NOT_SUPPORTED;
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    return fifo_bm_read(f, item);
#endif
}

int fifo_get_counter(fifo_t *f)
{
    if (f == NULL) return 0;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    return (f->queue != NULL) ? (int)uxQueueMessagesWaiting(f->queue) : 0;
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    int count;
    if ((f->mutex == NULL) || (xSemaphoreTake(f->mutex, pdMS_TO_TICKS(FIFO_MUTEX_TIMEOUT_MS)) != pdTRUE)) return 0;
    count = f->count;
    xSemaphoreGive(f->mutex);
    return count;
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    int count;
    fifo_irq_state_t irq_state;
    if (f->buf == NULL) return 0;
    FIFO_CRITICAL_ENTER(irq_state);
    count = f->count;
    FIFO_CRITICAL_EXIT(irq_state);
    return count;
#endif
}

int fifo_get_free(fifo_t *f)
{
    if (f == NULL) return 0;
    return f->depth - fifo_get_counter(f);
}
