//
// Created by os on 7/20/26.
//

#include "../h/RISCV.hpp"

//has to be not inline function, so ra can point to end of the function
void RISCV::popSppSpie() {
    asm volatile ("csrw sepc, ra");
    asm volatile ("sret");
}
