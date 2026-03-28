#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

int str_len(char *str);
void reverse(char *data);
void trans_char(char *buffer, float data, char *title);
void my_iova(char *buffer, int data, const uint8_t negitive);
void my_strcat(char *buffer, const char *str);

int main(void){
    char buffer[32];
    char str[] = "buffer: ";
    float pi = -0.1415;
    float test = 0.0;
    trans_char(buffer, pi, str);
    printf("%s\n", buffer);
    system("pause");
    return 0;
}
void trans_char(char *buffer, float data, char *title){
    uint8_t  i = 0;

    // condtion 有四種狀態:
    // 0x00 => 正整數
    // 0x01 => 正小數
    // 0x02 => 負整數
    // 0x03 => 負小數
    uint8_t condition = 0x00;

    // 如果有一些先導的字，先放入
    while(title[i] != '\0'){
        buffer[i] = title[i];
        i = i + 1;
    }
    buffer[i] = '\0'; 

    // 處理數值
    // 判斷是否為 0 
    if(data == 0.0){
        my_strcat(buffer, "0.000");
        return;
    }

    // 判斷是否為負值
    if(data < 0){
        condition = 0x02;
        data = -(data);
    }
    // 將浮點數DATA轉乘整數
    uint32_t scaled = (uint32_t) (data * 1000 + ((data < 0)? -0.5f: 0.5f));
    // 拆整數和小數點(3位)
    // INT
    uint32_t int_data = (uint32_t) scaled / 1000;
    // DECIMAL
    uint32_t dec_data = (uint32_t) scaled % 1000;

    // 設定BUFFER
    // INT BUFFER
    char int_buffer[8];
    // DECIMAL BUFFER
    char dec_buffer[8];

    // DATA TRANSVER TO CHAR
    my_iova(int_buffer, int_data, condition);

    condition |= (1 << 0);
    my_iova(dec_buffer, dec_data, condition);

    // 字串相連
    my_strcat(buffer, int_buffer);
    my_strcat(buffer, dec_buffer);
} 

void my_iova(char *buffer, int data, const uint8_t condition){
    uint8_t digit = 0;
    uint8_t i = 0;

    if(data == 0.0){
        buffer[i++] = '0';
    }else{
        while(data > 0){
            digit = data % 10;
            buffer[i++] =  '0' + digit;
            data /= 10;
        }
    }
    // 判斷條件
    if(condition == 0x00){};
    if(condition == 0x01){buffer[i++] = '.';}
    if(condition == 0x02){buffer[i++] = '-';}
    if(condition == 0x03){buffer[i++] = '.';}
    // 最後加上'\0'
    buffer[i] = '\0';
    reverse(buffer);
}

void my_strcat(char *buffer, const char *str){
    uint8_t i = 0;
    uint8_t j = 0;
    while(buffer[i] != '\0'){
        i++;
    }

    while(str[j] != '\0'){
        buffer[i++] = str[j++];
    }
    buffer[i] = '\0';
}


// LENGTH OF STRING
int str_len(char *str){
    int len = 0, counter = 0;
    while(str[counter] != '\0'){
        counter = counter + 1;
        len = len + 1;
    }
    return len;
}
// REVERSE STR
void reverse(char *data){
    // GET LEN
    int data_len = str_len(data);
    char *start = data;
    char *end = (data + data_len) - 1;

    while(start < end){
        char buffer = *start;
        *start = *end;
        *end = buffer;

        start = start + 1;
        end = end - 1;
    }
}

