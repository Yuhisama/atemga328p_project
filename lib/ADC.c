#include "adc.h"
#include <avr/io.h>

// 初始化ADC，設定參考電壓、分頻器與通道（僅能在初始化時選定通道）
// 參數: channel - 預設ADC通道(0~7)
static uint8_t adc_selected_channel = 0;
void ADC_Init(uint8_t channel) {
    channel &= 0x07; // 只允許0~7通道
    adc_selected_channel = channel; // 記錄選定通道
    ADMUX = (1<<REFS0) | (channel & 0x0F); // 設定參考電壓與通道
    ADCSRA = (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0); // 啟用ADC，分頻128
}

// 讀取初始化時選定的ADC通道值
// 回傳值: 選定通道的ADC轉換結果(10位元)
uint16_t ADC_Read(void) {
    // 這裡不再設定ADMUX，直接啟動轉換
    ADCSRA |= (1<<ADSC); // 啟動轉換
    while(ADCSRA & (1<<ADSC)); // 等待轉換完成
    return ADC; // 回傳ADC結果
}
