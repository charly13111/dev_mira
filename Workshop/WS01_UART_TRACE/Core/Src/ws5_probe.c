#include "ws5_probe.h"
#include "ws5_state.h"
#include "main.h"

uint32_t ws5_sum_plain(void)
{
#if 1
	uint32_t first = ws5_shadow;
    uint32_t second = ws5_shadow;
    return first + second;
#else
    //Ws05-20: simplification possible car third est réutilisable étant donné que ws5_shadow n'est pas en volatile,
    //sa valeur n'est pas rafraichie systématiquement (dépend de l'optimisation demandée lors de la compilation)
    uint32_t third = ws5_shadow;
    return (2*third);
#endif //
}

uint32_t ws5_sum_volatile(void)
{
    uint32_t first = ws5_ticks;
    uint32_t second = ws5_ticks;
    return first + second;
}

uint32_t ws5_add_limit(const uint32_t *value)
{
	//*value = 8U; // WS5_17: valeur non modifiable car const uint32_t *
	return *value + ws5_limit;
}

void ws5_increase_shadow(void)
{
	uint32_t other = 0U;
	uint32_t * const fixed_pointer = &ws5_shadow;
	//fixed_pointer = &other; // WS_18: la variable "other" étant déclarée en locale, son adresse est dans la stack (donc variable), elle ne peut être constante
	_UNUSED(other);
	++(*fixed_pointer);
}
