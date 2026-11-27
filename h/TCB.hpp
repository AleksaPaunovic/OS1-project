//
// Created by os on 7/22/26.
//

#ifndef PROJECT_BASE_TCB_HPP
#define PROJECT_BASE_TCB_HPP

#include "../lib/hw.h"


class TCB {
public:
    using Body = void (*)(void*);

    static TCB* running;

    bool isFinished() const {return state == FINISHED;}
    void setFinished() {state = FINISHED;}
    bool isBlocked() const {return state == BLOCKED;}
    void setBlocked() {state = BLOCKED;}
    bool isReady() const {return state == READY;}
    void setReady() {state = READY;}
    bool isSleeping() const {return state == SLEEPING;}
    void setSleeping() {state = SLEEPING;}
    bool isSemClosed() const {return semClosed;}
    void setSemClosed(bool value) {semClosed = value;}
    unsigned getSemRes() const {return semRes;}
    void setSemRes(unsigned value) {semRes = value;}
    time_t getTime() const {return time;}
    void setTime(time_t value) {time = value;}

    time_t getTimeSlice() {return timeSlice;}

    static int createIdleThread();
    static int createMainThread();
    static int createThread(TCB** handle, Body body, void* arg, void* stackSpace);
    static void yield();

    static int exit();

    TCB* next;
private:
    static TCB* previous;

    enum State {READY, BLOCKED, FINISHED, SLEEPING};
    uint8* userStack;
    uint8* systemStack;
    Body body;
    void* arg;
    State state;
    time_t timeSlice;
    bool semClosed;
    unsigned semRes;
    time_t time;

    struct Context {
        uint64 ra;
        uint64 sp;
        uint64 sscratch;
        uint64 sepc;
        uint64 sstatus;
    };

    Context context;

    static void threadWrapper();
    static void contextSwitch(Context* oldContext, Context* newContext);

    void* operator new(size_t size);
    void operator delete(void*);
    TCB(Body body, void* arg, void* userStackSpace, void* systemStackSpace);
    ~TCB();

    //change to size in bytes
    static constexpr size_t SYSTEM_STACK_SIZE_IN_BLOCKS = 128;
};

#endif //PROJECT_BASE_TCB_HPP
