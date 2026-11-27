//
// Created by os on 7/25/26.
//

#ifndef PROJECT_BASE_SLEEPSCHEDULER_HPP
#define PROJECT_BASE_SLEEPSCHEDULER_HPP
#include "TCB.hpp"


class SleepScheduler {
public:
    static SleepScheduler& getInstance();

    void tick();
    int sleep(time_t time);

private:
    SleepScheduler();
    void tryWake();

    TCB *head, *tail;
};


#endif //PROJECT_BASE_SLEEPSCHEDULER_HPP
