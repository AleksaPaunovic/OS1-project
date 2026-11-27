//
// Created by os on 7/24/26.
//

#ifndef PROJECT_BASE_SEM_HPP
#define PROJECT_BASE_SEM_HPP

#include "TCB.hpp"
#include "../lib/hw.h"

class Sem {
public:
    static int wait(Sem *sem);
    static int signal(Sem *sem);
    static int wait_n(Sem *sem, unsigned n);
    static int signal_n(Sem *sem, unsigned n);

    static int openSemaphore(Sem **handle, unsigned value);
    static int closeSemaphore(Sem *sem);

private:
    void* operator new(size_t size);
    void operator delete(void *ptr);

    Sem(unsigned init);

    int value;
    TCB* blockedHead;
    TCB* blockedTail;
};


#endif //PROJECT_BASE_SEM_HPP
