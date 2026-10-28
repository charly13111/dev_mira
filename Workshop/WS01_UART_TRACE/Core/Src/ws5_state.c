#include "ws5_state.h"

/* Une seule définition de chaque objet exporté. */
volatile uint32_t ws5_ticks = 0U;//WS5-10: Définition
uint32_t ws5_shadow = 0U;
const uint32_t ws5_limit = 3U;

/* Invisibles des autres unités de traduction. */
static uint32_t ws5_events = 0U; // Il est en static: il ne peut être vue en extern, donc inutile de le mettre dans le *.h

// Privée car static
static void ws5_record_event(void)
{
    ++ws5_events;
}
// Publique possible : à déclarer dans *.h
void ws5_reset(void)
{
    ws5_ticks = 0U;
    ws5_shadow = 0U;
    ws5_events = 0U;
}
// Publique possible : à déclarer dans *.h
void ws5_tick(void)
{
    ++ws5_ticks;
    //WS5-19
    uint32_t u32Local_ticks = ws5_ticks; // Lecture
    u32Local_ticks++; // Calcul
    ws5_ticks = u32Local_ticks; // Ecriture
    // ws5_ticks déclaré en volatile : s'assure de récupérer la dernière valeur
    //
    ++ws5_shadow;
    if (ws5_ticks == ws5_limit)
    {
        ws5_record_event();
    }
}
// Publique possible : à déclarer dans *.h
uint32_t ws5_get_events(void)
{
    return ws5_events; // Permet de récupérer une valeur privée (static)
}

uint32_t ws5_missing; // Ne pas le déclarer en externe car il n'existe nul part  !!!
uint32_t ws5_read_missing(void)
{
    return ws5_missing;
}

