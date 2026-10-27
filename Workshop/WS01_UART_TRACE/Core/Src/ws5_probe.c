#include "ws5_probe.h"
#include "ws5_state.h"

uint32_t ws5_shadow = 0U;

uint32_t ws5_sum_plain(void)
{
    uint32_t first = ws5_shadow;
    uint32_t second = ws5_shadow;
    return first + second;
}

uint32_t ws5_sum_volatile(void)
{
    uint32_t first = ws5_ticks;
    uint32_t second = ws5_ticks;
    return first + second;
}

uint32_t ws5_add_limit(const uint32_t *value)
{
    return *value + ws5_limit;
}

void ws5_increase_shadow(void)
{
    uint32_t * const fixed_pointer = &ws5_shadow;
    ++(*fixed_pointer);
}
