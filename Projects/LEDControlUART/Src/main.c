#include <stdio.h>
#include "uart.h"
#define PIN5 (1U<<5)
#define LED_PIN PIN5

int main(void)
{

	/*Initialize debug UART*/
	uart_init();
	GPIOA->MODER |= (1U<<10);  //  19: Set bit 10 to 1
	GPIOA->MODER &= ~(1U<<11); //  20: Set bit 11 to 0

	while(1)
	{

		int arr[15] = {};
		int *ptr = &(arr[0]);
		int num = 0;
		uart_read(ptr);
		if(arr[0] == 'b' && arr[1] == 'l' && arr[2] == 'i' && arr[3] == 'n' && arr[4] == 'k' ){
			num = arr[6] - '0';
			for(int i = 1; i <= num ; i++){
				GPIOA->ODR ^= LED_PIN;
				for(int j = 0 ; j < 500000 ; j++){};
				GPIOA->ODR ^= LED_PIN;
				for(int j = 0 ; j < 500000 ; j++){};

			}

		}

		else if((arr[0] == 'o') && (arr[1] =='n') && (arr[2] == '\0')){
			printf("Turning ON the LED\r\n");
			GPIOA->ODR |= LED_PIN;
		}else if((arr[0] == 'o') && (arr[1] == 'f') && (arr[2] == 'f') && (arr[3] == '\0')){
			printf("Turning OFF the LED \r\n");
			GPIOA->ODR &= ~LED_PIN;
		} else{
			printf("Enter a known command\r\n");
		}




	}
}
