#ifndef __FIFO_API_
#define __FIFO_API_

#include "GenericTypeDefs.h"

#define FIFO_IMPL_QUEUE       1
#define FIFO_IMPL_MUTEX       2
#define FIFO_IMPL_BAREMETAL   3

#ifndef FIFO_IMPL
#define FIFO_IMPL FIFO_IMPL_BAREMETAL
#endif

#if (FIFO_IMPL == FIFO_IMPL_QUEUE) || (FIFO_IMPL == FIFO_IMPL_MUTEX)
#include "freertos/FreeRTOS.h"
#endif
#if FIFO_IMPL == FIFO_IMPL_QUEUE
#include "freertos/queue.h"
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
#include "freertos/semphr.h"
#endif

#ifndef FIFO_MUTEX_TIMEOUT_MS
#define FIFO_MUTEX_TIMEOUT_MS 100
#endif
#ifndef FIFO_QUEUE_TIMEOUT_MS
#define FIFO_QUEUE_TIMEOUT_MS 100
#endif

#if FIFO_IMPL == FIFO_IMPL_BAREMETAL
/*
 * Default ports are provided for ARM Cortex-M and Espressif Xtensa cores
 * (ESP32, ESP32-S2 and ESP32-S3). Override these definitions for another MCU.
 * Interrupt masking protects only the core executing the function. Therefore,
 * a FIFO shared by both ESP32 cores requires an additional inter-core lock.
 */
#ifndef FIFO_CRITICAL_STATE_TYPE
#define FIFO_CRITICAL_STATE_TYPE U32
#endif
typedef FIFO_CRITICAL_STATE_TYPE fifo_irq_state_t;

#if !defined(FIFO_CRITICAL_ENTER) || !defined(FIFO_CRITICAL_EXIT)
#if defined(__XTENSA__)
static inline fifo_irq_state_t fifo_default_enter_critical(void)
{
    fifo_irq_state_t state;
    /* Save the complete PS register and raise INTLEVEL to 15. */
    __asm volatile ("rsil %0, 15" : "=a" (state) :: "memory");
    return state;
}
static inline void fifo_default_exit_critical(fifo_irq_state_t state)
{
    /* Restore the previous PS, including its original interrupt level. */
    __asm volatile ("wsr %0, ps\n\trsync" :: "a" (state) : "memory");
}
#define FIFO_CRITICAL_ENTER(state) do { (state) = fifo_default_enter_critical(); } while (0)
#define FIFO_CRITICAL_EXIT(state)  do { fifo_default_exit_critical(state); } while (0)
#elif defined(__arm__) || defined(__thumb__) || defined(__ARM_ARCH)
static inline fifo_irq_state_t fifo_default_enter_critical(void)
{
    fifo_irq_state_t state;
    __asm volatile ("mrs %0, primask\n\tcpsid i" : "=r" (state) :: "memory");
    return state;
}
static inline void fifo_default_exit_critical(fifo_irq_state_t state)
{
    __asm volatile ("msr primask, %0" :: "r" (state) : "memory");
}
#define FIFO_CRITICAL_ENTER(state) do { (state) = fifo_default_enter_critical(); } while (0)
#define FIFO_CRITICAL_EXIT(state)  do { fifo_default_exit_critical(state); } while (0)
#else
#error "FIFO bare-metal: unsupported CPU; define FIFO_CRITICAL_ENTER and FIFO_CRITICAL_EXIT"
#endif
#endif
#endif

#define FIFO_OK            1
#define FIFO_EMPTY         0
#define FIFO_FULL          0
#define FIFO_ERR_TIMEOUT  (-1)
#define FIFO_ERR_PARAM    (-2)
#define FIFO_ERR_INIT     (-3)
#define FIFO_ERR_ISR_NOT_SUPPORTED (-4)

typedef struct
{
    int item_size;
    int depth;
#if FIFO_IMPL == FIFO_IMPL_QUEUE
    QueueHandle_t queue;
#elif FIFO_IMPL == FIFO_IMPL_MUTEX
    U8 *buf;
    int size;
    volatile int head, tail, count;
    SemaphoreHandle_t mutex;
    bool buffer_allocated;
#elif FIFO_IMPL == FIFO_IMPL_BAREMETAL
    U8 *buf;
    int size;
    volatile int head, tail, count;
#else
#error "Invalid FIFO_IMPL selection"
#endif
} fifo_t;

/* Historical convention: false = success, true = error. */
/* buffer is mandatory in BAREMETAL mode; no dynamic allocation is performed. */
bool fifo_init(fifo_t *f, void *buffer, int depth, int item_size);
void fifo_deinit(fifo_t *f);
void fifo_clear(fifo_t *f);
int fifo_write(fifo_t *f, const void *item);
int fifo_read(fifo_t *f, void *item);
int fifo_write_from_isr(fifo_t *f, const void *item);
int fifo_read_from_isr(fifo_t *f, void *item);
int fifo_get_counter(fifo_t *f);
int fifo_get_free(fifo_t *f);

#endif
