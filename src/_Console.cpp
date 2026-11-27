//
// Created by os on 7/25/26.
//

#include "../h/_Console.hpp"

#include "../h/MemoryAllocator.hpp"

_Console::_Console() {
    inputBuffer = new Buffer();
    outputBuffer = new Buffer();
}

_Console&_Console::getInstance() {
    static _Console instance;
    return instance;
}

void _Console::init() {
    TCB* writer;
    size_t sizeInBlocks = (DEFAULT_STACK_SIZE + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    void* userStack = MemoryAllocator::getInstance().alloc(sizeInBlocks);
    TCB::createThread(&writer, writerBody, nullptr, userStack);
}

void _Console::writerBody(void*) {
    _Console& console = getInstance();
    while (true) {
        char c = console.outputBuffer->get();
        while (!((*(volatile uint8*)CONSOLE_STATUS) & CONSOLE_TX_STATUS_BIT));
        *(volatile char*)CONSOLE_TX_DATA = c;
    }
}

void _Console::handleConsoleInterrupt() {
    while ((*(volatile uint8*)CONSOLE_STATUS) & CONSOLE_RX_STATUS_BIT) {
        char c = *(volatile char*)CONSOLE_RX_DATA;
        inputBuffer->tryPut(c);
    }
}

void _Console::putc(char c) {
    outputBuffer->put(c);
}

char _Console::getc() {
    return inputBuffer->get();
}
