//
// Created by os on 7/25/26.
//

#include "../h/SleepScheduler.hpp"

#include "../h/Scheduler.hpp"

SleepScheduler::SleepScheduler() : head(nullptr), tail(nullptr) {}

SleepScheduler& SleepScheduler::getInstance() {
    static SleepScheduler instance;
    return instance;
}

void SleepScheduler::tick() {
    if (head == nullptr) return;
    head->setTime(head->getTime() - 1);
    tryWake();
}

int SleepScheduler::sleep(time_t time) {
    TCB* thread = TCB::running;
    thread->setSleeping();
    TCB *curr = head, *prev = nullptr;
    while (curr != nullptr && time >= curr->getTime()) {
        time -= curr->getTime();
        prev = curr;
        curr = curr->next;
    }
    thread->setTime(time);
    thread->next = curr;
    if (curr != nullptr) {
        curr->setTime(curr->getTime() - time);
    }
    if (prev == nullptr) {
        head = thread;
    }else {
        prev->next = thread;
    }
    if (thread->next == nullptr) tail = thread;
    TCB::yield();

    return 0;
}

void SleepScheduler::tryWake() {
    while (head != nullptr && head->getTime() == 0) {
        TCB* next = head->next;
        head->next = nullptr;
        head->setReady();
        Scheduler::getInstance().put(head);
        head = next;
    }
}

