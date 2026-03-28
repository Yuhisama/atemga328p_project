#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>


#define LED_PORT PORTD
#define LED_DDR DDRD

static const uint8_t _7LEDAD[10] = {
    0b10111111, // 0
    0b10000110, // 1
    0b11011011, // 2
    0b11001111, // 3
    0b11100110, // 4
    0b11101101, // 5
    0b11111101, // 6
    0b10100111, // 7
    0b11111111, // 8
    0b11101111  // 9
};

int main(void){
    uint8_t i = 0;
    // Init
    LED_DDR = 0xFF;

    while(1){
        LED_PORT = _7LEDAD[i];
        i = i + 1;
        if(i == 10) i = 0;
        _delay_ms(1000);
    }
    return 0;
}
