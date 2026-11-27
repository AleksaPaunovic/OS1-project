//
// Created by os on 7/25/26.
//

#ifndef PROJECT_BASE__CONSOLE_HPP
#define PROJECT_BASE__CONSOLE_HPP
#include "Buffer.hpp"


class _Console {
public:
    static _Console& getInstance();
    static void init();

    void putc(char c);
    char getc();

    void handleConsoleInterrupt();

private:
    _Console();

    static void writerBody(void*);

    Buffer* inputBuffer;
    Buffer* outputBuffer;
};


#endif //PROJECT_BASE__CONSOLE_HPP
