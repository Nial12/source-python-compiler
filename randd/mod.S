  cmp rax,rbx
  jne ERROR
  mov rax,0x01
  cmp rax,rbx
  jne ERROR
  mov rax,rcx
  mov rbx,rdx
  xor rdx,rdx
  idiv rbx
  mov rbx,rdx
  mov rax,0x01
  jmp END
ERROR:
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
