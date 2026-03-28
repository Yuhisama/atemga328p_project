#ifndef USART_H
#define USART_H

#include <avr/io.h>

// 初始化USART，設定鮑率
void USART_Init(unsigned int ubrr);
// 傳送一個字元資料
void USART_Transmit(unsigned char data);
// 傳送字串（以\0結尾）
void USART_SendString(const char* str);

#endif
