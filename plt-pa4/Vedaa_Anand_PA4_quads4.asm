.section .data
    fmt_int: .string "%d\n"
    fmt_str: .string "%s\n"
    fmt_read: .string "%d"

    a: .long 0
    b: .long 0
.section .text
.globl main

main:
    pushq %rbp
    movq %rsp, %rbp

L0:
    movl a(%rip), %eax
    cmpl b(%rip), %eax
    jl L2
L1:
    jmp L3
L2:
    movl $1, a(%rip)
L3:
    movl a(%rip), %eax
    cmpl b(%rip), %eax
    jg L5
L4:
    jmp L6
L5:
    movl $2, a(%rip)
L6:
    movl a(%rip), %eax
    cmpl b(%rip), %eax
    jle L8
L7:
    jmp L9
L8:
    movl $3, a(%rip)
L9:
    movl a(%rip), %eax
    cmpl b(%rip), %eax
    jge L11
L10:
    jmp L12
L11:
    movl $4, a(%rip)
L12:
    movl a(%rip), %eax
    cmpl b(%rip), %eax
    je L14
L13:
    jmp L15
L14:
    movl $5, a(%rip)
L15:
    movl a(%rip), %eax
    cmpl b(%rip), %eax
    jne L17
L16:
    jmp L0
L17:
    movl $6, a(%rip)
L18:
    movl $0, %eax
    leave
    ret
