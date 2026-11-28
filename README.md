# OS1-project
# Multithreaded Kernel for RISC-V (C++ / Assembly)

A small but functional time-sharing operating system kernel with thread support, built as a university project for the Operating Systems 1 course at the School of Electrical Engineering, University of Belgrade (ETF). It targets the RV64IMA RISC-V architecture and runs on the QEMU emulator. The kernel is statically linked with the user application into a single program, as in embedded systems. Everything was implemented from scratch: no standard library and no host OS services, and the provided `mem.lib` and `console.lib` helpers were not used.

## Features

- **Memory allocator:** first-fit contiguous allocation with a sorted free list, a header block per allocation, merging of adjacent free blocks, and basic checks on `mem_free`
- **Threads:** creation, termination, and context switching (`thread_create`, `thread_exit`, `thread_dispatch`), each thread with its own user stack and system stack
- **Time sharing and preemption:** asynchronous context switching on timer interrupts, with a time slice per thread
- **Scheduler:** FIFO ready queue with a dedicated idle thread
- **Semaphores:** counting semaphores with `sem_open`, `sem_close`, `sem_wait`, `sem_signal`, and the `sem_wait_n` and `sem_signal_n` variants; closing a semaphore wakes blocked threads with an error
- **Sleeping threads:** `time_sleep` with a list of sleeping threads that is updated on every timer tick
- **Console I/O:** `getc` and `putc` backed by bounded buffers, a keyboard interrupt handler, and a dedicated kernel thread that writes to the console
- **C++ API:** `Thread`, `Semaphore`, `PeriodicThread`, and `Console` classes

## Architecture

The kernel exposes three layers to user programs:

- **ABI:** system calls through the `ecall` instruction, with the call code and arguments passed in registers
- **C API:** a procedural wrapper around the ABI (`syscall_c`)
- **C++ API:** object-oriented classes on top of the C API (`syscall_cpp`)

Inside the kernel:

| Component | Responsibility |
|---|---|
| `trap.S`, `handleTrap` | A single trap routine for system calls, timer interrupts, and console interrupts. It saves all registers on the thread's system stack and dispatches by cause. |
| `TCB` | Thread control block and context switching (`contextSwitch.S`) |
| `Scheduler` | FIFO ready queue and the idle thread |
| `SleepScheduler` | Sleeping threads, woken on timer ticks |
| `Sem` | Semaphores with a blocked-thread queue |
| `MemoryAllocator` | Singleton allocator used by `new`, `delete`, stacks, and kernel objects |
| `Buffer`, `_Console` | Bounded producer-consumer buffers and the console driver |

Design choices:
- **Kernel stack per thread:** kernel code runs on a separate system stack of each thread, so a context switch is a normal call inside the kernel. The stack switch happens at the start and end of the trap routine through `sscratch`.
- **Mutual exclusion:** the hardware masks interrupts on trap entry, so kernel code runs without being preempted. This is enough for a single-processor system.
- **Intrusive lists:** the ready queue and semaphore queues link threads through a pointer inside the `TCB`, which avoids extra allocations.
- **Console buffers:** a `Buffer` is a bounded circular buffer guarded by semaphores. The keyboard interrupt handler fills the input buffer, and a kernel thread drains the output buffer to the console.
- **Singletons:** the allocator, scheduler, sleep scheduler, and console are singletons.

## Tech stack

- C++ and RISC-V assembly (RV64IMA)
- GCC for RISC-V, Make
- QEMU emulator
- Developed in CLion

## Build and run

This repository contains only my code (`src/` and `h/`). To build it, use the base project provided by the course (`Makefile`, linker script, `hw.lib`, and the test application `app.lib`), which is not included here.

1. Copy `src/` and `h/` into the base project, replacing the originals.
2. Run:
   ```
   make qemu
   ```
