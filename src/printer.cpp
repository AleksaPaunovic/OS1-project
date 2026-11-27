//
// Created by os on 7/20/26.
//

#include "../h/printer.hpp"

#include "../h/_Console.hpp"
#include "../lib/console.h"

void printString(const char *string) {
    while (*string != '\0') {
        __putc(*string);
        string++;
    }
    __putc('\n');
}

void printNumber(uint64 number) {
    if (number == 0) {
        __putc('0');
        return;
    }
    int cnt = 0;
    short digits[64];
    while (number != 0) {
        digits[cnt++] = number % 10;
        number /= 10;
    }
    cnt--;
    for (; cnt >= 0; cnt--) {
        __putc('0' + digits[cnt]);
    }
    __putc('\n');
}
