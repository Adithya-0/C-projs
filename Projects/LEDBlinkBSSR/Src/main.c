#include "stm32f4xx.h"
#define GPIOAEN (1U<<0)
#define BSRR_PIN_H (1U<<5)
#define BSRR_PIN_L (1U<<21)
int main(){
	 RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U<<10);  //  19: Set bit 10 to 1
	GPIOA->MODER &= ~(1U<<11);
	while(1){
		for(int i = 0; i < 1000000; i++){};
			GPIOA->BSRR |= BSRR_PIN_H;
			for(int i = 0; i < 1000000; i++){}
			GPIOA->BSRR |= BSRR_PIN_L;
	}
}
