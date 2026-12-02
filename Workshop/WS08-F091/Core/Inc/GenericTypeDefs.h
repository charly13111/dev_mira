#ifndef __GENERIC_TYPE_DEFS_H_
#define __GENERIC_TYPE_DEFS_H_

#include <string.h>
#include <stdio.h>
#include "main.h"

#define SCLASS volatile
#define SCLASS_STATIC static

typedef void (*type_CallBack_p)( void* ) ;

typedef struct s_Flag
{
  unsigned char   b0:1;
  unsigned char   b1:1;
  unsigned char   b2:1;
  unsigned char   b3:1;
  unsigned char   b4:1;
  unsigned char   b5:1;
  unsigned char   b6:1;
  unsigned char   b7:1;
} t_Flag;

#define bool unsigned char
#define U8 unsigned char
#define U16  unsigned short
#define U32  unsigned long
#define S8 signed char
#define s8 signed char
#define S16 signed short
#define s16 signed short
#define S32 signed long
#define s32 signed long
//#define NULL 0
#define false 0
#define true 1
#define FALSE false
#define TRUE true

#ifndef NULL
#define NULL 0
#endif

#define _WS_ENTER(X) {}
#define _UNUSED_VAR(_VAR) {_VAR=_VAR;}
#define _NOP() {U8 u8LocalValue=0;_UNUSED_VAR(u8LocalValue);}

#define output_toggle(X,Y)		HAL_GPIO_TogglePin(X,Y)
#define output_high(X)     HAL_GPIO_WritePin(X,GPIO_PIN_SET)
#define output_low(X)      HAL_GPIO_WritePin(X,GPIO_PIN_RESET)
#define input_state     HAL_GPIO_ReadPin

/******/

#endif //__GENERIC_TYPE_DEFS_H_
