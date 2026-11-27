//
// Created by os on 7/20/26.
//

#include "../h/MemoryAllocator.hpp"
#include "../h/RISCV.hpp"
#include "../lib/hw.h"
#include "../lib/console.h"
#include "../h/printer.hpp"
#include "../h/Sem.hpp"
#include "../h/SleepScheduler.hpp"
#include "../h/syscall_c.hpp"
#include "../h/TCB.hpp"
#include "../h/_Console.hpp"

//args points to locations on stack where registers a0,...,a7 are saved, starting with a0
extern "C" void handleTrap(uint64 *args) {
    uint64 scause = RISCV::r_scause();
    static time_t timer = 0;

    if (scause == RISCV::SOFTWARE_INTERRUPT) {
        //timer
        RISCV::mc_sip(RISCV::SSIP);
        timer++;
        SleepScheduler::getInstance().tick();

        if (timer >= TCB::running->getTimeSlice()) {
            timer = 0;
            TCB::yield();
        }
    }else if (scause == RISCV::EXTERNAL_HARDWARE_INTERRUPT) {
        //console
        int irq = plic_claim();
        if (irq == CONSOLE_IRQ) {
            _Console::getInstance().handleConsoleInterrupt();
        }
        plic_complete(irq);
    }else if (scause == RISCV::ECALL_USER || scause == RISCV::ECALL_SUPERVISOR) {
        //system calls
        uint64 sepc = RISCV::r_sepc();
        sepc += 4;
        RISCV::w_sepc(sepc);
        uint64 code = args[0];

        switch (code) {
            case MEM_ALLOC:
                args[0] = (uint64)MemoryAllocator::getInstance().alloc((size_t)args[1]);
                break;
            case MEM_FREE:
                args[0] = (uint64)MemoryAllocator::getInstance().free((void*)args[1]);
                break;
            case THREAD_CREATE:
                args[0] = (uint64)TCB::createThread((TCB**)args[1], (TCB::Body)args[2], (void*)args[3], (void*)args[4]);
                break;
            case THREAD_EXIT:
                TCB::exit();
                break;
            case THREAD_DISPATCH:
                TCB::yield();
                break;
            case SEM_OPEN:
                args[0] = Sem::openSemaphore((Sem**)args[1], (unsigned)args[2]);
                break;
            case SEM_CLOSE:
                args[0] = Sem::closeSemaphore((Sem*)args[1]);
                break;
            case SEM_WAIT:
                args[0] = Sem::wait((Sem*)args[1]);
                break;
            case SEM_SIGNAL:
                args[0] = Sem::signal((Sem*)args[1]);
                break;
            case SEM_WAIT_N:
                args[0] = Sem::wait_n((Sem*)args[1], (unsigned)args[2]);
                break;
            case SEM_SIGNAL_N:
                args[0] = Sem::signal_n((Sem*)args[1], (unsigned)args[2]);
                break;
            case TIME_SLEEP:
                args[0] = (uint64)SleepScheduler::getInstance().sleep((time_t)args[1]);
                break;
            case GETC:
                args[0] = _Console::getInstance().getc();
                break;
            case PUTC:
                _Console::getInstance().putc((char)args[1]);
                break;
            default:
                printString("Unknown system call code!");
                break;
        }

    }else {
        //exception
        //printString("Unknown trap cause!\n");
        printNumber(RISCV::r_sepc());
        if (scause == RISCV::ILLEGAL_INSTRUCTION) {
            printString("ILLEGAL_INSTRUCTION\n");
        }else if (scause == RISCV::ILLEGAL_READING_ADDRESS) {
            printString("ILLEGAL_READING_ADDRESS\n");
        }else if (scause == RISCV::ILLEGAL_WRITING_ADDRESS) {
            printString("ILLEGAL_WRITING_ADDRESS\n");
        }
    }

}
