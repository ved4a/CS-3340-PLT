.section .data
    fmt_int: .string "%d\n"
    fmt_str: .string "%s\n"
    fmt_read: .string "%d"

    x: .long 0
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
    movl 0(%rbp), %eax
    leave
    ret
L6:
    movl $5, %eax
    pushq %rax
L7:
    call f
    addq $8, %rsp
    movl %eax, t2(%rip)
L8:
    movl $3, %eax
    pushq %rax
L9:
    call f
    addq $8, %rsp
    movl %eax, t3(%rip)
L10:
    movl t3(%rip), %eax
    pushq %rax
L11:
    movl t2(%rip), %eax
    pushq %rax
L12:
    call g
    addq $16, %rsp
    movl %eax, t4(%rip)
L13:
    movl t4(%rip), %eax
    movl %eax, x(%rip)
L14:
    movl $0, %eax
    leave
    ret
