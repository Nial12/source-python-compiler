cmp rax, 0x10
je none
jmp not_none
none:
mov rax,0x0
ret
not_none:
cmp rax, 0x04
je arr
cmp rax, 0x08
je arr
ret
arr:
mov rax, QWORD PTR [rbx]
ret

