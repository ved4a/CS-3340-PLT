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
    movl $3, %eax
    imull $4, %eax
    movl %eax, t0(%rip)
L1:
    movl $2, %eax
    addl t0(%rip), %eax
    movl %eax, t1(%rip)
L2:
    movl $10, %eax
    cltd
    movl $2, %ecx
    idivl %ecx
    movl %eax, t2(%rip)
L3:
    movl t1(%rip), %eax
    subl t2(%rip), %eax
    movl %eax, t3(%rip)
L4:
    movl t3(%rip), %eax
    movl %eax, result(%rip)
L5:
    movl $2, %eax
    addl $3, %eax
    movl %eax, t4(%rip)
L6:
    movl $4, %eax
    subl $1, %eax
    movl %eax, t5(%rip)
L7:
    movl t4(%rip), %eax
    imull t5(%rip), %eax
    movl %eax, t6(%rip)
L8:
    movl t6(%rip), %eax
    movl %eax, result(%rip)
L9:
    movl $0, %eax
    leave
    ret
