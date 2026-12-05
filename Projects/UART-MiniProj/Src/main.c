#include <stdio.h>
#include "uart.h"


int main(void)
{

	/*Initialize debug UART*/
	uart_init();


	while(1)
	{
		int ch = uart_read();

		printf("Key : %c  | Decimal : %d  | Hex : %#x | Bin : ", ch, ch, ch);
		for(int i = 7; i >= 0 ; i--){
			printf("%d", (ch >> i) & 1U);
		}
		printf("\r\n");



	}
}
