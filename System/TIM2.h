#ifndef __TIM2_H__
#define __TIM2_H__

#include "stm32f10x.h"                  // Device header
#include "key.h"   
#include "sensormodules.h"
#include "buzzer.h"
#include "delay.h"
#include "led.h"
#include "relay.h"
#include "fan.h"

extern uint8_t oledPages;

void Timer2_Init(u16 Prescaler, u16 Period);


#endif
