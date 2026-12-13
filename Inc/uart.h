#ifndef UART_H_
#define UART_H_

#include "stm32f030x8.h"

void uart2_tx_init(void);
void uart2_write_char(char ch);
void uart2_write_string(const char *text);


#endif /* UART_H_ */
