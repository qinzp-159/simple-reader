#ifndef __UART3_H
#define __UART3_H

#include "Control.h"

void Uart3_Init(uint32_t Baut);
void Serial3_SendByte(uint8_t Byte);
void Serial3_SendArray(uint8_t *Array, uint16_t Length);
void Serial3_SendString(char *String);
void Serial3_SendNumber(uint32_t Number, uint8_t Length);
void Healthy_Data(void);

#endif
