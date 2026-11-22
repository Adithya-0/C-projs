#include "rythm_matcher.h"
#define GPIOAEN (1U<<0)
#define PIN5 (1U<<5)
#define LED_PIN PIN5
#define GPIOCEN (1U<<2)
#define BTN (1U<<13)
#define CTRL_COUNTFLAG (1U<<16)
#define CTRL_ENABLE (1U << 0)
#define CTRL_CLCKSRC (1U<<2)
#define ONE_MSEC_LOAD 16000
#define MAX_TAPS 20
void glow(uint32_t arr1[] , uint32_t arr2[], uint32_t index){
	uint32_t n = 0;
	while(n <= index){
		SysTick->LOAD = ONE_MSEC_LOAD -1;
		SysTick->VAL = 0;
		SysTick->CTRL = CTRL_CLCKSRC;
		SysTick->CTRL |= CTRL_ENABLE;
		GPIOA->ODR |= LED_PIN;
		for(uint32_t i = 0; i <arr1[n] ; i++){
			while((SysTick->CTRL & CTRL_COUNTFLAG) == 0){};
		}
		SysTick->CTRL = 0;
		GPIOA->ODR &= ~LED_PIN;


		SysTick->LOAD = ONE_MSEC_LOAD -1;
		SysTick->VAL = 0;
		SysTick->CTRL = CTRL_CLCKSRC;
		SysTick->CTRL |= CTRL_ENABLE;
		for(uint32_t i = 0; i <arr2[n] ; i++){
				while((SysTick->CTRL & CTRL_COUNTFLAG) == 0){};
			}

		SysTick->CTRL = 0;
		n++;
	}

}
int main(){
	uint32_t index = 0;
	RCC->AHB1ENR |= GPIOAEN;
	RCC->AHB1ENR |= GPIOCEN;
	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &= ~(1U<<11);
	GPIOC->MODER &= ~(1U<<26);
	GPIOC->MODER &= ~(1U<<27);
	while(1){
		uint32_t x_ms_arr[MAX_TAPS] = {0};
		uint32_t gap_arr[MAX_TAPS] = {0};
		uint32_t *pointer_to_first_el_x_ms_arr = &(x_ms_arr[0]);
		uint32_t *pointer_to_first_el_gap_arr = &(gap_arr[0]);
		index = store_info(pointer_to_first_el_x_ms_arr , pointer_to_first_el_gap_arr);
		GPIOA->ODR |= LED_PIN;
		for(uint32_t i = 0 ; i < 250000 ; i++){};
		GPIOA->ODR &= ~LED_PIN;
		for(uint32_t i = 0 ; i < 250000 ; i++){};
		GPIOA->ODR |= LED_PIN;
		for(uint32_t i = 0 ; i < 250000 ; i++){};
		GPIOA->ODR &= ~LED_PIN;
		for(uint32_t i = 0 ; i < 2000000 ; i++){};
		glow(x_ms_arr , gap_arr , index);





	}


}
