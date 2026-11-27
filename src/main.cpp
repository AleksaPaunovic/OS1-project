#include "../h/printer.hpp"
#include "../h/RISCV.hpp"
#include "../h/TCB.hpp"
#include "../h/_Console.hpp"
#include "../h/syscall_c.hpp"

extern "C" void trap();

void userMain();

void userMain() {
    printString("user Main\n");
}

static sem_t userMainDone;

static void userMainWrapper(void*) {
    userMain();
    sem_signal(userMainDone);
    thread_exit();
}

int main() {
    RISCV::w_stvec((uint64)&trap);

    if (TCB::createMainThread() != 0) return -1;

    if (TCB::createIdleThread() != 0) return -1;

    _Console::init();

    if (sem_open(&userMainDone, 0) != 0) return -1;

    thread_t userThread;
    if (thread_create(&userThread, userMainWrapper, nullptr) != 0) return -1;

    RISCV::w_sstatus(RISCV::r_sstatus() | (1UL << 1));
    asm volatile("csrs sie, %0" : : "r"((1UL << 1) | (1UL << 9)));

    sem_wait(userMainDone);

    asm volatile("csrc sstatus, %0" : : "r"(1UL << 1));
    sem_close(userMainDone);

    RISCV::halt();
    return 0;
}