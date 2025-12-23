#ifndef __ADCX_H
#define __ADCX_H

#include "stm32f10x.h"                  // Device header

void ADCX_Init(void);

void Get_Average_MQ2_PPM(uint16_t *ppm);

uint8_t Get_flame_Percentage(void);
#endif
