#include "rythm_matcher.h"
#define CTRL_ENABLE (1U << 0)
#define CTRL_CLCKSRC (1U<<2)
#define CTRL_COUNTFLAG (1u<<16)
#define ONE_MSEC_LOAD 16000
#define BTN (1U<<13)
#define MAX_TAPS 20
uint32_t store_info(uint32_t *arr1 , uint32_t *arr2){
	uint32_t x_ms = 0;
	uint32_t gap_ms = 0;
	uint32_t index = 0;
	while ((GPIOC->IDR & BTN) != 0) {};
	while(gap_ms < 2000 && index<= 19){
		x_ms = 0;
		gap_ms = 0;
		SysTick->LOAD = ONE_MSEC_LOAD -1;
		SysTick->VAL = 0;
		SysTick->CTRL = CTRL_CLCKSRC;
		SysTick->CTRL |= CTRL_ENABLE;
		while((GPIOC->IDR & BTN) == 0){
			if((SysTick->CTRL & CTRL_COUNTFLAG) != 0){
				x_ms++;
			}

		}
		SysTick->CTRL = 0;


		SysTick->LOAD = ONE_MSEC_LOAD -1;
		SysTick->VAL = 0;
		SysTick->CTRL = CTRL_CLCKSRC;
		SysTick->CTRL |= CTRL_ENABLE;
		while((GPIOC->IDR & BTN) != 0){
			if((SysTick->CTRL & CTRL_COUNTFLAG) != 0){
				gap_ms++;
				if(gap_ms >= 2000){
					break;
				}

			}
		}
		SysTick->CTRL = 0;
		*(arr1 + index) = x_ms;
		*(arr2 + index) = gap_ms;
		index++;

	}
	return index - 1;



}



