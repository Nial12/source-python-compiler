  mov rcx,0x01
  cmp rax,rcx
  jne ERROR
  neg rbx
  jmp END
ERROR:
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
