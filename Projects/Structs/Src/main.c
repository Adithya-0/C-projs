#include <stdint.h>
#include "stm32f4xx.h"
#define GPIOAEN (1U<<0)
#define PIN5 (1U<<5)
#define LED_PIN PIN5
int main(void)
{
    //  18: Enable clock access to GPIOA
    RCC->AHB1ENR |= GPIOAEN;

    GPIOA->MODER |= (1U<<10);  //  19: Set bit 10 to 1
    GPIOA->MODER &= ~(1U<<11); //  20: Set bit 11 to 0

    //  21: Start of infinite loop
    while(1)
    {
    	//  22: Toggle PA5(LED_PIN)
    	for(int i = 0; i < 1000000; i++){};
    	GPIOA->ODR |= LED_PIN;
		for(int i = 0; i < 1000000; i++){}
		GPIOA->ODR &= ~LED_PIN;

    }  //  23: End of infinite loop

}  //  24: End of main function
