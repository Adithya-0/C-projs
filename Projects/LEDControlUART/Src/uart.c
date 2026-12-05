#include <stdint.h>
#include <stdio.h>
#include "uart.h"
#include <stdbool.h>
#define GPIOAEN		(1U<<0)
#define UART2EN		(1U<<17)

#define DBG_UART_BAUDRATE		115200
#define SYS_FREQ				16000000
#define APB1_CLK				SYS_FREQ
#define CR1_TE					(1U<<3)
#define CR1_RE					(1U<<2)
#define CR1_UE					(1U<<13)
#define SR_TXE					(1U<<7)
#define SR_RXE  				(1U<<5)


static void uart_set_baudrate(uint32_t periph_clk,uint32_t baudrate);
void uart_write(int ch);

int __io_putchar(int ch)
{
	uart_write(ch);
	return ch;
}

void uart_init(void)
{

	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER &= ~(1U<<4);
	GPIOA->MODER |=(1U<<5);


	GPIOA->MODER  &= ~(1U<<6);
	GPIOA->MODER |= (1U<<7);


	GPIOA->AFR[0] |=(1U<<8);
	GPIOA->AFR[0] |=(1U<<9);
	GPIOA->AFR[0] |=(1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);

	GPIOA->AFR[0] |=(1U<<12);
	GPIOA->AFR[0] |=(1U<<13);
	GPIOA->AFR[0] |=(1U<<14);
	GPIOA->AFR[0] &=~(1U<<15);




     RCC->APB1ENR |=	UART2EN;


     uart_set_baudrate(APB1_CLK,DBG_UART_BAUDRATE);


     USART2->CR1 = CR1_TE;
     USART2->CR1 |= CR1_RE;

     USART2->CR1 |= CR1_UE;
}

void uart_write(int ch)
{

	while(!(USART2->SR & SR_TXE)){}
	USART2->DR =(ch & 0xFF);


}
static uint16_t compute_uart_bd(uint32_t periph_clk,uint32_t baudrate)
{
	return((periph_clk + (baudrate/2U))/baudrate);
}

static void uart_set_baudrate(uint32_t periph_clk,uint32_t baudrate)
{
	USART2->BRR = compute_uart_bd(periph_clk,baudrate);
}

void uart_read(int *ptr_to_arr){

	int i =0;
	int ch = 0;
	uart_write('>');
	while(true){

		while((USART2->SR & SR_RXE) == 0){}
		ch = USART2->DR;
		uart_write(ch);
		if(ch == '\r' || ch == '\n'){
			printf("\r\n");
			if(i<=14){
				*(ptr_to_arr + i) = '\0';
			}
			break;
		}
		if(i <=14){
			*(ptr_to_arr + i) = ch;
		}
		i++;
	}


}



