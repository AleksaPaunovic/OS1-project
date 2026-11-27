//
// Created by os on 7/24/26.
//

#include "../h/Sem.hpp"

#include "../h/MemoryAllocator.hpp"
#include "../h/Scheduler.hpp"
#include "../lib/hw.h"

void* Sem::operator new(size_t size) {
   return MemoryAllocator::getInstance().alloc((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE);
}

void Sem::operator delete(void *ptr) {
   MemoryAllocator::getInstance().free(ptr);
}

Sem::Sem(unsigned init) : value((int)init), blockedHead(nullptr), blockedTail(nullptr) {}

int Sem::openSemaphore(Sem **handle, unsigned value) {
    Sem *sem = new Sem(value);
    if (sem == nullptr) return -1;
    *handle = sem;
    return 0;
}

int Sem::closeSemaphore(Sem *sem) {
    if (sem->blockedHead != nullptr) {
        for (TCB* curr = sem->blockedHead; curr != nullptr;) {
            TCB* next = curr->next;
            curr->setReady();
            curr->setSemClosed(true);
            Scheduler::getInstance().put(curr);
            curr = next;
        }
    }
    sem->blockedHead = sem->blockedTail = nullptr;
    delete sem;
    return 0;
}

int Sem::wait(Sem *sem) {
    return wait_n(sem, 1);
}

int Sem::signal(Sem *sem) {
    return signal_n(sem, 1);
}

int Sem::wait_n(Sem *sem, unsigned n) {
    if (sem->value >= (int)n) {
        sem->value -= n;
        return 0;
    }
    TCB* curr = TCB::running;
    curr->setSemRes((int)n - sem->value);
    sem->value = 0;
    curr->next = nullptr;
    curr->setBlocked();
    if (sem->blockedTail == nullptr) {
        sem->blockedHead = sem->blockedTail = curr;
    }else {
        sem->blockedTail->next = curr;
        sem->blockedTail = curr;
    }
    TCB::yield();
    if (TCB::running->isSemClosed()) {
        TCB::running->setSemClosed(false);
        return -1;
    }
    return 0;
}

int Sem::signal_n(Sem *sem, unsigned n) {
    sem->value += n;
    while (sem->blockedHead != nullptr && sem->value >= (int)sem->blockedHead->getSemRes()) {
        TCB* tcb = sem->blockedHead;
        sem->value -= tcb->getSemRes();
        sem->blockedHead = tcb->next;
        if (sem->blockedHead == nullptr) sem->blockedTail = nullptr;
        tcb->next = nullptr;
        tcb->setSemRes(0);
        tcb->setReady();
        Scheduler::getInstance().put(tcb);
    }
    return 0;
}
