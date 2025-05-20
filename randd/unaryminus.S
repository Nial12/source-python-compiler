  cmp rax,1
  jne MISC_ERROR
  neg rbx
  jmp END
MISC_ERROR:
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800007f5 # position
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000BC6 # mismatched types
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000b82 # type 1
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000B79 # \n
  call rcx
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
