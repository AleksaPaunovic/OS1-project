.global trap
.align 4
trap:
    #switching to system stack
    csrrw sp, sscratch, sp

    #saving context
    addi sp, sp, -256
    .irp index, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    sd x\index, \index * 8(sp)
    .endr

    #a0 = x10, a1 = x11,...
    addi a0, sp, 80
    call handleTrap

    #restoring context
    .irp index, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    ld x\index, \index * 8(sp)
    .endr

    addi sp, sp, 256
    #switching to user stack
    csrrw sp, sscratch, sp
    sret