#ifndef __GENERIC_TYPE_DEFS_H_
#define __GENERIC_TYPE_DEFS_H_

#include <string.h>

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

#define ROM

/** Macro **/
/*#define output_toggle(__X,__Y)					__X->ODR ^= (U8)__Y
#define output_high(__X,__Y)     (__X->ODR |= (U8)__Y)
#define output_low(__X,__Y)       (__X->ODR &= (U8)(~__Y))
#define input_state(__X,__Y)        ((U8)__X->IDR) & __Y */
#define output_toggle(X)		{if(GPIO_ReadInputDataBit(X)==Bit_SET){GPIO_ResetBits(X);}else{GPIO_SetBits(X);}}
#define output_high(X)		{GPIO_SetBits(X);}
#define output_low(X)		{GPIO_ResetBits(X);}
#define input_state(X)     GPIO_ReadInputDataBit(X)
#define output_port_setvalue(X,Y) {}
#define input_port_getvalue 0

#define ws_memcpy(prt1,prt2,size1) memcpy((void*)prt1,(void*)prt2,size1)
#define ws_memcmp(prt1,prt2,size1)  memcmp((void*)prt1,(void*)prt2,size1)
#define ws_memset(prt1,value1,size1)  memset((void*)prt1,value1,size1)
#define ws_memmove(prt1,prt2,size1) memmove((void*)prt1,(void*)prt2,size1)

#define _WS_ENTER(X) {}

#ifdef _USE_DBG_PRINTF
	#include <stdio.h>
	#define DBG_PRINTF(...) printf(__VA_ARGS__)
#else
	#define DBG_PRINTF(...)
#endif //_USE_DBG_PRINTF

#define _UNUSED_VAR(_VAR) {_VAR=_VAR;}

/******/

#endif //__GENERIC_TYPE_DEFS_H_
