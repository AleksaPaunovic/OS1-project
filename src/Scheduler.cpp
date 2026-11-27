//
// Created by os on 7/22/26.
//

#include "../h/Scheduler.hpp"

#include "../h/MemoryAllocator.hpp"

Scheduler &Scheduler::getInstance() {
    static Scheduler instance;
    return instance;
};

Scheduler::Scheduler() : idle(nullptr), head(nullptr), tail(nullptr) {}

void Scheduler::setIdle(TCB *idleThread) {
    idle = idleThread;
}

TCB* Scheduler::getIdle() const {
    return idle;
}

TCB* Scheduler::get() {
    if (head == nullptr) return idle; //TODO change later, add idle thread
    //while (head == nullptr);
    TCB* curr = head;
    head = head->next;
    curr->next = nullptr;
    return curr;
}

void Scheduler::put(TCB *tcb) {
    tcb->next = nullptr;
    if (head == nullptr) {
        head = tcb;
    }else {
        if (tail) tail->next = tcb;
    }
    tail = tcb;
}
