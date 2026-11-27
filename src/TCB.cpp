//
// Created by os on 7/22/26.
//

#include "../h/TCB.hpp"

#include "../h/MemoryAllocator.hpp"
#include "../h/RISCV.hpp"
#include "../h/Scheduler.hpp"

TCB* TCB::running = nullptr;
TCB* TCB::previous = nullptr;

TCB::TCB(Body body, void* arg, void* userStackSpace, void* systemStackSpace)
    : next(nullptr), userStack((uint8*)userStackSpace), systemStack((uint8*)systemStackSpace), body(body),
        arg(arg), state(READY), timeSlice(DEFAULT_TIME_SLICE), semClosed(false), semRes(0), time(0) {
    context.sp = (uint64)&userStack[DEFAULT_STACK_SIZE];
    context.ra = (uint64)&threadWrapper;
    context.sscratch = (uint64)&systemStack[SYSTEM_STACK_SIZE_IN_BLOCKS * MEM_BLOCK_SIZE];
    context.sepc = RISCV::r_sepc();
    context.sstatus = RISCV::r_sstatus();
}

TCB::~TCB() {
    MemoryAllocator::getInstance().free(systemStack);
    MemoryAllocator::getInstance().free(userStack);
}

void* TCB::operator new(size_t size) {
    return MemoryAllocator::getInstance().alloc((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE);
}

void TCB::operator delete(void* tcb) {
    MemoryAllocator::getInstance().free(tcb);
}

void idleBody(void*) {
    while (true);
}

int TCB::createIdleThread() {
    uint8* systemStackSpace = (uint8*)MemoryAllocator::getInstance().alloc(SYSTEM_STACK_SIZE_IN_BLOCKS);
    if (systemStackSpace == nullptr) return -1;
    size_t sizeInBlocks = (DEFAULT_STACK_SIZE + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    uint8* userStackSpace = (uint8*)MemoryAllocator::getInstance().alloc(sizeInBlocks);
    if (userStackSpace == nullptr) {
        MemoryAllocator::getInstance().free(systemStackSpace);
        return -1;
    }
    TCB* newThread = new TCB(idleBody, nullptr, userStackSpace, systemStackSpace);
    if (newThread == nullptr) {
        MemoryAllocator::getInstance().free(systemStackSpace);
        MemoryAllocator::getInstance().free(userStackSpace);
        return -1;
    }
    Scheduler::getInstance().setIdle(newThread);
    return 0;
}

int TCB::createMainThread() {
    uint8* systemStackSpace = (uint8*)MemoryAllocator::getInstance().alloc(SYSTEM_STACK_SIZE_IN_BLOCKS);
    if (systemStackSpace == nullptr) return -1;
    TCB* newThread = new TCB(nullptr, nullptr, nullptr, systemStackSpace);
    if (newThread == nullptr) {
        MemoryAllocator::getInstance().free(systemStackSpace);
        return -1;
    }
    running = newThread;
    RISCV::w_sscratch((uint64)&systemStackSpace[SYSTEM_STACK_SIZE_IN_BLOCKS * MEM_BLOCK_SIZE]);
    return 0;
}

int TCB::createThread(TCB** handle, Body body, void* arg, void *stackSpace) {
    if (body == nullptr) return -1; //think about initial thread
    void* systemStackSpace = MemoryAllocator::getInstance().alloc(SYSTEM_STACK_SIZE_IN_BLOCKS);
    if (systemStackSpace == nullptr) {
        return -1;
    }
    TCB* newThread = new TCB(body, arg, stackSpace, systemStackSpace);
    if (newThread == nullptr) {
        MemoryAllocator::getInstance().free(systemStackSpace);
        return -1;
    }
    *handle = newThread;
    Scheduler::getInstance().put(newThread);

    return 0;
}

void TCB::threadWrapper() {
    //RISCV::popSppSpie();
    running->body(running->arg);
    exit();
}

void TCB::yield() {
    TCB *oldThread = running;
    if (oldThread->isReady() && oldThread != Scheduler::getInstance().getIdle()) Scheduler::getInstance().put(oldThread);
    TCB *newThread = Scheduler::getInstance().get();
    running = newThread;
    previous = oldThread;
    contextSwitch(&oldThread->context, &newThread->context);
    if (previous != nullptr) {
        if (previous->isFinished()) delete previous;
        previous = nullptr;
    }
}

int TCB::exit() {
    running->setFinished();
    yield();
    return 0;
}