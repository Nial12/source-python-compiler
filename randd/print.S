BITS 64
global _start

_start:
mov rax, 0xFFFFFFFFFFFFFFFF
mov r13, 0x8000000000000000 
and r13,rax
test r13,r13
jz FIRST_DIGIT
mov r12, rax
mov rax, 1
mov rdi, 1
mov rdx, 1
push '-'
mov rsi, rsp
syscall
sub rsp, 1
mov rax, r12
IMUL rax, -1

FIRST_DIGIT:
mov r13, 10 ; a 64 bit ten
mov r8, 0
mov rdx, 0
mov r10, 10000000000000000000 ; set the digit getter
div r10
mov r12, rdx ; r12 will store the still unprinted digits (as a number)
;test r8, r8
;jnz 0 ;print one digit
test rax, rax
jnz PRINT; print one digit
;cette adresse

LOOP:
mov rdx, 0
mov rax, r10
div r13 ; divide by ten the digit getter | actualize the digit getter no need to set rdx to 0 as r10 is 10^n
mov r10, rax
test r10,r10
jz ZERO_CHECK; end function
mov rax, r12 
div r10 ;get the nth digit with r10 = 10^n
mov r12, rdx

mov r9, 0 ;+  3 + 3 + 2 + 7 + 2;l'adresse au niveau de digit 18
test r8, r8
jnz PRINT;print one digit
test rax, rax
jnz PRINT; print one digit
;cette adresse
jmp LOOP

PRINT:
mov r8, 0x01
add rax, '0'
push rax
mov rax, 1
mov rdi, 1
mov rdx, 1
mov rsi, rsp
syscall
sub rsp, 8
jmp LOOP


PRINT_END:
mov r8, 0x01
add rax, '0'
push rax
mov rax, 1
mov rdi, 1
mov rdx, 1
mov rsi, rsp
syscall
sub rsp, 8
jmp END

ZERO_CHECK:
test r8,r8
mov rax, 0
jz PRINT_END

END:
mov r8, 0x01
mov rax, 0x0A
push rax
mov rax, 1
mov rdi, 1
mov rdx, 1
mov rsi, rsp
syscall
mov rax, 0x3c
mov rdi, 0
syscall
