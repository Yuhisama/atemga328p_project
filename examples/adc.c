#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

// ADC INIT
void adc_init(void);
// ADC READ
uint16_t adc_read(void);

int main(void){
    // ADC INIT
    adc_init();
    // INIT PD0 AND PD1 AS OUTPUT
    DDRD = (1 << PD0) | (1 << PD1);

    while(1){
        // ADC READ
        uint16_t value = adc_read();

        // 判斷是否高於 2.5 V -> 1023 * 2.5/5 ~= 512
        if(value > 512){
            PORTD &= ~(1 << PD0);
            PORTD |= (1 << PD1);
        }else{
            PORTD &= ~(1 << PD1);
            PORTD |= (1 << PD0);
        }

        _delay_ms(250);
     }
}

// ADC INIT
void adc_init(void){
    ADMUX |= (1 << REFS0); // 選擇參考電壓 AVcc，輸出通道為 ADC0
    ADCSRA = (1 << ADEN)    // ENABLE ADC
            | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // prascale adc
}
// ADC READ
uint16_t adc_read(void){
    // START ADC
    ADCSRA |= (1 << ADSC);
    // WAIT ADC 
    while((ADCSRA & (1 << ADSC)));
    return ADC;
}