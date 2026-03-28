#ifndef STRUTILS.H
#define STRUTILS.H

#include <stdint.h>

int str_len(char *str);
void reverse(char *data);
void trans_char(char *buffer, float data, char *title);
void my_iova(char *buffer, int data, const uint8_t negitive);
void my_strcat(char *buffer, const char *str);

#endif