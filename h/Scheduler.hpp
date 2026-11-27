//
// Created by os on 7/22/26.
//

#ifndef PROJECT_BASE_SCHEDULER_HPP
#define PROJECT_BASE_SCHEDULER_HPP
#include "TCB.hpp"


class Scheduler {
public:
    static Scheduler& getInstance();

    TCB* get();
    void put(TCB* tcb);

    void setIdle(TCB* idleThread);
    TCB* getIdle() const;

private:
    Scheduler();

    TCB* idle;

    TCB* head;
    TCB* tail;
};


#endif //PROJECT_BASE_SCHEDULER_HPP
