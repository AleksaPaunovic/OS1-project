//
// Created by os on 7/25/26.
//

#ifndef PROJECT_BASE_BUFFER_HPP
#define PROJECT_BASE_BUFFER_HPP
#include "Sem.hpp"


class Buffer {
public:
    Buffer();
    ~Buffer();

    void* operator new(size_t size);
    void operator delete(void* ptr);

    void put(char c);
    char get();

    void tryPut(char c);

private:
    static constexpr int BUFFER_SIZE = 256;

    int head, tail;
    char *buffer;
    Sem *itemAvailable, *spaceAvailable, *mutex;
};



#endif //PROJECT_BASE_BUFFER_HPP
