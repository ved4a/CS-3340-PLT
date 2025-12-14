.section .data
    fmt_int: .string "%d\n"
    fmt_str: .string "%s\n"
    fmt_read: .string "%d"

    a: .long 0
    b: .long 0
    c: .long 0
    result: .quad 0
    str_const_1: .string "Done"
    str_const_0: .string "a is max"
.section .text
.globl main

main:
    pushq %rbp
    movq %rsp, %rbp

L0:
    movl 0(%rbp), %eax
    cmpl 0(%rbp), %eax
    jg L2
L1:
    jmp L4
L2:
    movl 0(%rbp), %eax
    movl %eax, 0(%rbp)
L3:
    jmp L0
L4:
    movl 0(%rbp), %eax
    movl %eax, 0(%rbp)
L5:
    movl 0(%rbp), %eax
    leave
    ret
L6:
    movl $10, a(%rip)
L7:
    movl $20, b(%rip)
L8:
    movl $0, c(%rip)
L9:
    movl c(%rip), %eax
    cmpl $5, %eax
    jl L11
L10:
    jmp L26
L11:
    movl c(%rip), %eax
    addl $1, %eax
    movl %eax, t0(%rip)
L12:
    movl t0(%rip), %eax
    movl %eax, c(%rip)
L13:
    movl b(%rip), %eax
    pushq %rax
L14:
    movl a(%rip), %eax
    pushq %rax
L15:
    call max
    addq $16, %rsp
    movl %eax, t1(%rip)
L16:
    movl t1(%rip), %eax
    movl %eax, a(%rip)
L17:
    movl a(%rip), %eax
    cmpl b(%rip), %eax
    jge L19
L18:
    jmp L23
L19:
    leaq str_const_0(%rip), %rax
    movq %rax, result(%rip)
L20:
    movl b(%rip), %eax
    addl c(%rip), %eax
    movl %eax, t2(%rip)
L21:
    movl t2(%rip), %eax
    movl %eax, b(%rip)
L22:
    jmp L9
L23:
    movl a(%rip), %eax
    imull $2, %eax
    movl %eax, t3(%rip)
L24:
    movl t3(%rip), %eax
    movl %eax, a(%rip)
L25:
    jmp L9
L26:
    leaq str_const_1(%rip), %rax
    movq %rax, result(%rip)
L27:
    movl $0, %eax
    leave
    ret
