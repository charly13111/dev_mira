#ifndef APPLICATION_H
#define APPLICATION_H

#include "GenericTypeDefs.h"
#include "board_config.h"
#include "debug_api.h"

typedef enum
{
  _LUNDI = 0,
  _MARDI,
  _MERCREDI,
  _JEUDI,
  _VENDREDI,
  _SAMEDI,
  _DIMANCHE,
  _LUN_DIM,
  _SAM_DIM,
  _LUN_VEN,
  _AUCUN
} WeekDay_e;

typedef struct s_Time
{
  WeekDay_e Jour;
  U8 Heures;
  U8 Minutes;
  U8 Secondes;
  U8 TimeAutoUpdate;
} t_Time ;

void application_init(void);
void application_process(void);

#endif /* APPLICATION_H */
