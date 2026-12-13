#include "uart.h"

#define GPIOAEN	(1U<<17)
#define UART2EN (1U<<17) //USART2 clock enable

#define CR1_TE  (1U<<3)
#define CR1_RE  (1U<<2)

#define CR1_UE	(1U<<0)
#define SR_RXNE	(1U<<5)

void uart2_tx_init(void)
{
	RCC->AHBENR |= GPIOAEN;

	RCC->APB1ENR |= UART2EN;

	//AF1 routes USART2 TX to PA2
	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(0xFU<<8)) | (1U<<8);

	//Setting PA2to Alternate function mode
	GPIOA->MODER = (GPIOA->MODER & ~(3U<<4)) | (1U<<5);

	//Setting BRR
	USART2->BRR = 69U;

	//Enableing TE and UE enables the USART
	USART2->CR1 |= (1U<<3);
	USART2->CR1	|= (1U<<0);
}

void uart2_write_char(char ch)
{
	while(!(USART2->ISR & USART_ISR_TXE))
	{
		//Wait until TDR can accept another byte
	}

	USART2->TDR = (uint8_t)ch;
}

//we take the text as a pointer and then loops throught it character by character and send it to thee write_char function
void uart2_write_string(const char *text)
{
	unsigned int i = 0;

	while(text[i] != '\0')
	{
		uart2_write_char(text[i]);
		i++;
	}
}
