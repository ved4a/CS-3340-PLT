.section .data
    fmt_int: .string "%d\n"
    fmt_str: .string "%s\n"
    fmt_read: .string "%d"

    result: .long 0
.section .text
.globl main

main:
    pushq %rbp
    movq %rsp, %rbp

L0:
L1:
    movl 0(%rbp), %eax
    movl %eax, 0(%rbp)
L2:
    movl 0(%rbp), %eax
    leave
    ret
L3:
L4:
    movl 0(%rbp), %eax
    movl %eax, 0(%rbp)
L5:
L6:
    movl 0(%rbp), %eax
    movl %eax, 0(%rbp)
L7:
    movl 0(%rbp), %eax
    leave
    ret
L8:
    movl $3, %eax
    pushq %rax
L9:
    movl $5, %eax
    pushq %rax
L10:
    call add
    addq $16, %rsp
    movl %eax, t3(%rip)
L11:
    movl t3(%rip), %eax
    movl %eax, result(%rip)
L12:
    movl $0, %eax
    leave
    ret
