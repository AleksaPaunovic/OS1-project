.global _ZN3TCB13contextSwitchEPNS_7ContextES1_
.type _ZN3TCB13contextSwitchEPNS_7ContextES1_, @function
_ZN3TCB13contextSwitchEPNS_7ContextES1_:
    #saving to context to oldContext
    sd ra, 0 * 8(a0)
    sd sp, 1 * 8(a0)
    csrr t0, sscratch
    sd t0, 2 * 8(a0)
    csrr t0, sepc
    sd t0, 3 * 8(a0)
    csrr t0, sstatus
    sd t0, 4 * 8(a0)

    #restoring context from newContext
    ld ra, 0 * 8(a1)
    ld sp, 1 * 8(a1)
    ld t0, 2 * 8(a1)
    csrw sscratch, t0
    ld t0, 3 * 8(a1)
    csrw sepc, t0
    ld t0, 4 * 8(a1)
    csrw sstatus, t0

    ret


