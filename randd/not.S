  mov r9,0x80000258
  call r9
  cmp rax,0x00
  jne TRUE
  mov rbx,0x01
  jmp END
TRUE:
  mov rbx,0x00
END:
  mov rax,0x02
