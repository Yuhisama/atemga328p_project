#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>
// TIME DELAY
// t = n * p * T
// n = machine cycles (counting 數)
// p = prescaler factor (clock source prescaler的數值，有 1, 8, 64, 256, 1024)
// T = Machine cycles period: T = 1/f (MCU的主頻)
// exmples
// 有一個MCU的是 1MHz，今天想要讓 PORTD 的 PD0 跑 10Hz
// 我們已知 f = 1MHz，那 T = 1 * 10^-6(s)
// 我們想要讓 PD0 跑 10Hz，所以一個週期是 0.1(s)，那一個週期是兩個 t ，也就是說 t = 0.05(s)
// 那利用上面的公式 t = n * p * T 
// => 0.05 = n * p * (1 * (10^-6))
// 那由於在 TIME0 這邊 TCNT0 只能存 0~255(8-BITS)，所以 p 要盡量大，所以我們選擇 p = 1024
// => 0.05 = n * 1024 * (1 * (10^-6))
// => n = 50



int main(void){
    
    // 將MCU主頻開成 1 MHz，有兩種方式 
    // => 第一種: 將 CKDIV8 開啟; 第二種: 設定 CLKPR
    CLKPR = (1 << CLKPCE);
    CLKPR = (1 << CLKPS1) | (1 << CLKPS0);

    // 設定 PD0 設為輸出
    DDRD |= (1 << PD0);
    // 設定輸出起始為 0 ，當成方波 LOW 
    PORTD &= ~(1 << PD0);
    
    while(1){
        // 設定 Timer 初值
        TCNT0 = 206; // n = 50, 256 - 50 = 206;
        // 設定 normal 模式，和 p = 1024，即 {CS02, CS01, CS00} = {1, 0, 1}
        TCCR0A = 0x00;
        TCCR0B = 0x05;
        // 等待 Timer overflower
        while((TIFR0 & (1 << TOV0)) == 0);
        // 關閉 clock source
        TCCR0B = 0x00;
        // Reset TOV0 
        TIFR0 |= (1 << TOV0);
        // TOGGLE PD0
        PORTD ^= (1 << PD0);
    }
    return 0;
}
