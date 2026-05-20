#ifndef __UART1_H
#define __UART1_H

#include "Control.h"

void Uart1_Init(uint32_t Baut);
void Serial1_SendByte(uint8_t Byte);
void Serial1_SendArray(uint8_t *Array, uint16_t Length);
void Serial1_SendString(char *String);
void Serial1_SendNumber(uint32_t Number, uint8_t Length);
void Serial1_Printf(char *format, ...);

#endif
