#ifndef __SYSTICK_H
#define __SYSTICK_H

#include "stm32f10x.h"

void SysTick_Init(void);
void Delay_us(__IO u32 nTime);

void delay_us(u32 nus) ;


void delay_ms(u16 nms) ;

void delay(__IO u32 ss);

#endif /* __SYSTICK_H */
