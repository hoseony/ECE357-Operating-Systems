# hello.s

     .section .data
msg: .ascii "Hello World\n"
     msg_len = . -msg

     .section .text
     .globl _start

_start:
    # write(1, msg, msg_len)
    movq        $1,        %rax # syscall #1: write
    movq        $1,        %rdi # arg 1: fd = 1
    movq        $msg,      %rsi # arg 2: buf = address of msg
    movq        $msg_len,  %rdx # arg 3: count = msg_len
    syscall
