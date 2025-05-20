mov     r9, rdi
mov     rax, 12
mov     rdi, 0
syscall
mov     r8,  rax
mov     rdx, rax
add     rdx, r9
add     rdx, 8
mov     rax, 12
mov     rdi, rdx
syscall
mov     rax, r8
ret
