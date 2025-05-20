cmp rax, 0x10
je none
jmp not_none
none:
xor rax, rax
ret
not_none:
cmp rax, 0x04
je arr
cmp rax, 0x08
je arr
mov rax, rbx
ret
arr:
mov rax, QWORD PTR [rbx]
ret
nop
