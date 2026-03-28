#define F_CPU 8000000UL // 定義CPU頻率為8MHz
#include <avr/io.h>         // AVR硬體暫存器定義
#include <util/delay.h>     // 延遲功能
#include "lib/usart.h"     // USART功能
#include "lib/adc.h"       // ADC功能
#include <stdio.h>          // 字串格式化

int main(void) {
    char buffer[16];
    USART_Init(51); // 初始化USART，設定鮑率為9600 (8MHz時)
    ADC_Init(0);      // 初始化ADC，預設通道設為0
    USART_SendString("Hello World"); // 透過USART傳送到虛擬終端
    while (1) {
        uint16_t adc_value = ADC_Read(); // 讀取初始化時選定的ADC通道數值
        snprintf(buffer, sizeof(buffer), "%u\r\n", adc_value); // 將ADC值轉成字串
        USART_SendString(buffer); // 透過USART傳送到虛擬終端
        _delay_ms(500); // 延遲0.5秒
    }
    return 0;
}
