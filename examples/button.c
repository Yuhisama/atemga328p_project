#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>

#define _SETPIN(x) (1<<x)

#define LED_PORT PORTD
#define LED_DDR DDRD
#define BUTTON_DDR DDRB
#define BUTTON_PORT PORTB
#define BUTTON_PIN PINB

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
    uint8_t last_state = 1; // pull-up 預設為高
    LED_DDR = 0xFF;
    BUTTON_DDR &= ~(1 << PB0);
    BUTTON_PORT |= (1 << PB0);

    while(1){
        // 按鈕偵測+去彈跳
        if(!(BUTTON_PIN & (1 << PB0)) && last_state) {
            _delay_ms(20); // debounce
            if(!(BUTTON_PIN & (1 << PB0))) {
                LED_PORT = _7LEDAD[i];
                i++;
                if(i == 10) i = 0;
            }
            last_state = 0;
        }
        if((BUTTON_PIN & (1 << PB0))) {
            last_state = 1;
        }
    }
    return 0;
}
