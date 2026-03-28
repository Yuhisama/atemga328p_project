#ifndef ADC_H
#define ADC_H

#include <avr/io.h>

// 初始化ADC，設定參考電壓、分頻器與通道（僅能在初始化時選定通道）
// 參數: channel - 預設ADC通道(0~7)
void ADC_Init(uint8_t channel);
// 讀取初始化時選定的ADC通道值
uint16_t ADC_Read(void);

#endif
