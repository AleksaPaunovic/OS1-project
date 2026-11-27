//
// Created by os on 7/21/26.
//

#include "../h/syscall_c.hpp"
#include "../h/RISCV.hpp"

//puts arguments into expected registers automatically and return value to register a0
uint64 syscall(uint64 code, uint64 arg1 = 0, uint64 arg2 = 0, uint64 arg3 = 0, uint64 arg4 = 0) {
    asm volatile ("ecall");
    uint64 ret = RISCV::r_a0();
    return ret;
}

//size is in bytes
void *mem_alloc(size_t size) {
    size_t sizeInBlocks = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    uint64 ret = syscall(MEM_ALLOC, (uint64)sizeInBlocks);
    return (void*)ret;
}

int mem_free(void *start) {
    uint64 ret = syscall(MEM_FREE, (uint64)start);
    return (int)ret;
}

int thread_create(thread_t *handle, void (*start_routine)(void *), void *arg) {
    void *stackSpace = mem_alloc(DEFAULT_STACK_SIZE);
    if (stackSpace == nullptr) return -1;
    uint64 ret = syscall(THREAD_CREATE, (uint64)handle, (uint64)start_routine, (uint64)arg, (uint64)stackSpace);
    if (ret != 0) mem_free(stackSpace);
    return (int)ret;
}

int thread_exit () {
    uint64 ret = syscall(THREAD_EXIT);
    return (int)ret;
}

void thread_dispatch () {
    syscall(THREAD_DISPATCH);
}

int sem_open (sem_t* handle, unsigned init) {
    uint64 ret = syscall(SEM_OPEN, (uint64)handle, (uint64)init);
    return (int)ret;
}

int sem_close (sem_t handle) {
    uint64 ret = syscall(SEM_CLOSE, (uint64)handle);
    return (int)ret;
}

int sem_wait (sem_t id) {
    uint64 ret = syscall(SEM_WAIT, (uint64)id);
    return (int)ret;
}

int sem_signal(sem_t id) {
    uint64 ret = syscall(SEM_SIGNAL, (uint64)id);
    return (int)ret;
}

int sem_wait_n(sem_t id, unsigned n) {
    uint64 ret = syscall(SEM_WAIT_N, (uint64)id, (uint64)n);
    return (int)ret;
}

int sem_signal_n(sem_t id, unsigned n) {
    uint64 ret = syscall(SEM_SIGNAL_N, (uint64)id, (uint64)n);
    return (int)ret;
}

int time_sleep(time_t time) {
    uint64 ret = syscall(TIME_SLEEP, (uint64)time);
    return (int)ret;
}

char getc() {
    uint64 ret = syscall(GETC);
    return (char)ret;
}

void putc (char c) {
    syscall(PUTC, (uint64)c);
}
