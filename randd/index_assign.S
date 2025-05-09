  cmp rax,0x10
  jne ERROR
  cmp rbx,0x01
  jne ERROR
  cmp [rcx],rdx
  jnge ERROR
  add rcx,8
  mov rax,rdx
  mov r8,0x10
  mul r8
  add rcx,rax
  # mov rax,[rcx]
  # mov rbx,[rcx+8]
  jmp END
ERROR:
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
