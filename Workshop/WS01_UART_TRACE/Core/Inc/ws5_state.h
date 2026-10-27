#ifndef WS5_STATE_H
#define WS5_STATE_H

#include <stdint.h>

/* Déclarations publiques : le stockage se trouve dans ws5_state.c. */
extern volatile uint32_t ws5_ticks; //WS5-10: Déclaration
extern uint32_t ws5_shadow;
extern const uint32_t ws5_limit;

void ws5_reset(void);
void ws5_tick(void);
uint32_t ws5_get_events(void);
uint32_t ws5_read_missing(void);

#endif
