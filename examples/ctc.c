#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
// 這邊是 CTC MODE 範例
// Use Timer0 to count 14 machine cycles
// CTC 的特性就是，我們不用特別設定 TCNT0，它會讓其從0開始計數到何OCR0A相同時，OCF0A就會從0變成1

int main(void){
    OCR0A = 13;                // 設定比較值 => 當 TCNT0 計到 13 就產生 Compare Match
    TCCR0A = (1 << WGM01);     // 啟用 CTC 模式 (WGM01=1, WGM00=0)

    while(1){
        TCCR0B |= (1 << CS00);                // ✅ 啟用 Timer（沒有 prescaler，f = F_CPU）
        while((TIFR0 & (1 << OCF0A)) == 0);   // 等待 Compare Match 發生
        TCCR0B = 0x00;                        // 停止 Timer（防止重複比對）
        TIFR0 |= (1 << OCF0A);                // 清除 Compare Flag
    }
}