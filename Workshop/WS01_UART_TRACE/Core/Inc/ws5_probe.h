#ifndef WS5_PROBE_H
#define WS5_PROBE_H

#include <stdint.h>

uint32_t ws5_sum_plain(void);
uint32_t ws5_sum_volatile(void);
uint32_t ws5_add_limit(const uint32_t *value);
void ws5_increase_shadow(void);

#endif
