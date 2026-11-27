//
// Created by os on 7/20/26.
//

#ifndef PROJECT_BASE_RISCV_HPP
#define PROJECT_BASE_RISCV_HPP
#include "../lib/hw.h"



class RISCV {
public:
    //sip register bits
    static constexpr uint64 SSIP = (1UL << 1);  //software interrupt pending
    static constexpr uint64 SEIP = (1UL << 9);  //external interrupt pending

    static constexpr uint64 SOFTWARE_INTERRUPT = (1UL << 63 | 1UL);  //timer
    static constexpr uint64 EXTERNAL_HARDWARE_INTERRUPT = (1UL << 63 | 9UL);  //console
    static constexpr uint64 ILLEGAL_INSTRUCTION = (2UL);
    static constexpr uint64 ILLEGAL_READING_ADDRESS = (5UL);
    static constexpr uint64 ILLEGAL_WRITING_ADDRESS = (7UL);
    static constexpr uint64 ECALL_USER = (8UL);  //system calls
    static constexpr uint64 ECALL_SUPERVISOR = (9UL);

    static void popSppSpie();

    static void pushRegisters();
    static void popRegisters();

    static void w_stvec(uint64 stvec);

    static uint64 r_scause();

    static uint64 r_sepc();
    static void w_sepc(uint64 sepc);

    static uint64 r_sstatus();
    static void w_sstatus(uint64 status);

    static uint64 r_sscratch();
    static void w_sscratch(uint64 scratch);

    static uint64 r_a0();

    //setting bits in sip register
    static void ms_sip(uint64 mask);

    //clearing bits in sip register
    static void mc_sip(uint64 mask);

    static void halt();

};


inline void RISCV::w_stvec(uint64 stvec) {
    asm volatile ("csrw stvec, %[stvec]" : : [stvec] "r" (stvec));
}

inline void RISCV::ms_sip(uint64 mask) {
    asm volatile ("csrs sip, %[mask]" : : [mask] "r" (mask));
}

inline void RISCV::mc_sip(uint64 mask) {
    asm volatile ("csrc sip, %[mask]" : : [mask] "r" (mask));
}

inline uint64 RISCV::r_scause() {
    uint64 scause;
    asm volatile ("csrr %[scause], scause" : [scause] "=r" (scause));
    return scause;
}

inline uint64 RISCV::r_sepc() {
    uint64 sepc;
    asm volatile ("csrr %[sepc], sepc" : [sepc] "=r" (sepc));
    return sepc;
}

inline void RISCV::w_sepc(uint64 sepc) {
    asm volatile ("csrw sepc, %[sepc]" : : [sepc] "r" (sepc));
}

inline uint64 RISCV::r_sstatus() {
    uint64 sstatus;
    asm volatile ("csrr %[sstatus], sstatus" : [sstatus] "=r" (sstatus));
    return sstatus;
}

inline void RISCV::w_sstatus(uint64 sstatus) {
    asm volatile ("csrw sstatus, %[sstatus]" : : [sstatus] "r" (sstatus));
}

inline uint64 RISCV::r_sscratch() {
    uint64 sscratch;
    asm volatile ("csrr %[sscratch], sscratch" : [sscratch] "=r" (sscratch));
    return sscratch;
}

inline void RISCV::w_sscratch(uint64 sscratch) {
    asm volatile ("csrw sscratch, %[sscratch]" : : [sscratch] "r" (sscratch));
}

inline uint64 RISCV::r_a0() {
    uint64 a0;
    asm volatile ("mv %[a0], a0" : [a0] "=r" (a0));
    return a0;
}

inline void RISCV::halt() {
    asm volatile (
        "li t0, 0x100000\n\t"
        "li t1, 0x5555\n\t"
        "sw t1, 0(t0)\n\t"
    );
}

#endif //PROJECT_BASE_RISCV_HPP
