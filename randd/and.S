  cmp rax,0x02
  jne ERROR
  cmp rbx,0x02
  jne ERROR

  jmp END
ERROR:
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
