#ifndef __UART2_H
#define __UART2_H

#include "Control.h"

void Uart2_Init(uint32_t Baut);
void Usart2_SendString(unsigned char *str, unsigned short len);

#endif
