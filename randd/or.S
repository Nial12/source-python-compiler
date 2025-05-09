  mov r8,rbx
  mov rbx,rcx
  mov r9,0x80000258
  call r9
  cmp rax,0x00
  jne TRUE
  mov rax,r8
  mov rbx,rdx
  mov r9,0x80000258
  call r9
  cmp rax,0x00
  jne TRUE
  mov rbx,0x00
  jmp END
TRUE:
  mov rbx,0x01
END:
  mov rax,0x02
