/*
 * sensor.c
 *
 *  Created on: 3 oct. 2026
 *      Author: charl
 */

#include "sensor.h"

uint32_t count;

static uint16_t clamp(uint16_t x)
{
	return x;
}

uint16_t sensor_convert(uint16_t raw)
{
	clamp(raw);


	return raw;
}

