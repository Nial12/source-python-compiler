  cmp rax,0x01
  jne ERROR
  cmp rbx,0x00
  jnge ERROR

  mov rax,0x10
  mul rbx
  add rax,8
  mov rdi,rax
  push rbx
  mov r8,0x800000ae
  call r8
  pop rbx
  mov [rax],rbx
  mov rcx,rax
  add rax,8
  xor rdx,rdx
LOOP:
  cmp rbx,0x00
  je END
  mov QWORD PTR [rax],0x01
  mov [rax+8],rdx
  add rax,0x10
  sub rbx,1
  add rdx,1
  jmp LOOP
ERROR: 
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
  mov rbx,rcx
  mov rax,0x08
