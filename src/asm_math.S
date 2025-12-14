.section .text
.global asm_poly_add_mod

asm_poly_add_mod:
    pushq   %rbp
    movq    %rsp, %rbp

    movw    $3329, %r8w

loop_start:
    cmpq    $0, %rcx
    je      loop_end

    movw    (%rsi), %ax
    addw    (%rdx), %ax

    cmpw    %r8w, %ax
    jl      store_val
    subw    %r8w, %ax

store_val:
    movw    %ax, (%rdi)

    addq    $2, %rdi
    addq    $2, %rsi
    addq    $2, %rdx
    decq    %rcx
    jmp     loop_start

loop_end:
    popq    %rbp
    ret