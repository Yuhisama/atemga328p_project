#include "usart.h"
#include <avr/io.h>

// 初始化USART，設定鮑率
void USART_Init(unsigned int ubrr) {
    UBRR0H = (unsigned char)(ubrr>>8); // 設定鮑率高8位元
    UBRR0L = (unsigned char)ubrr;      // 設定鮑率低8位元
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);    // 啟用接收與傳送
    UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);  // 8位元資料, 1停止位元
}

// 傳送一個字元資料
void USART_Transmit(unsigned char data) {
    while (!(UCSR0A & (1<<UDRE0)));    // 等待緩衝區為空
    UDR0 = data;                       // 寫入資料開始傳送
}

// 傳送字串（以\0結尾）
void USART_SendString(const char* str) {
    while(*str) {
        USART_Transmit(*str++);        // 逐字元傳送
    }
}
