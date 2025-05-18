  cmp rax,rbx
  jne ERROR
  cmp rbx,0x01
  jne ERROR
  mov rax,rcx
  mov rbx,rdx
  xor rdx,rdx
  idiv rbx
  mov rbx,rdx
  mov rax,0x01
  jmp END
ERROR:
  mov rcx,0x800006F0
  mov rdi,0x04
  mov rsi,0x800007f5
  call rcx
  mov rsi,0x800009D9
  call rcx
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
