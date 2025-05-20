  cmp rax,rbx
  jne MISC_ERROR
  cmp rbx,0x01
  jne ERROR
  mov rax,rcx
  mov rbx,rdx
  xor rdx,rdx
  idiv rbx
  mov rbx,rdx
  mov rax,0x01
  jmp END
MISC_ERROR:
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800007f5 # position
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x8000081D # mismatched types
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000b82 # type 1
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000B35 # and 
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000B5D # type 2
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000B42 # in
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x8000080B # opp
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000B79 # \n
  call rcx
  mov rax,0x3c
  mov rdi,0x1
  syscall
ERROR:
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800007f5 # position
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800009D9 # non integer type in %
  call rcx
  mov rcx,0x800006F0
  mov rdi,0x04
  mov rsi,0x80000B79 # \n
  call rcx
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
