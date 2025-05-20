  cmp rax,rbx
  jne MISC_ERROR
  cmp rax,0x01
  je INT
  cmp rax,0x04
  je STR
  jmp MISC_ERROR
INT:
  cmp rcx,rdx
  jg TRUE
  jmp FALSE
STR:
  mov rax,[rcx]
  add rcx,8
  mov rbx,[rdx]
  add rdx,8
LOOP:
  cmp rax,0x00
  je FALSE
  cmp rbx,0x00
  je TRUE
  mov r8b,[rdx]
  cmp [rcx],r8b
  jg TRUE
  jl FALSE
  add rcx,1
  add rdx,1
  sub rax,1
  sub rbx,1
  jmp LOOP
FALSE:
  mov rax,0x02
  mov rbx,0x00
  jmp END
TRUE:
  mov rax,0x02
  mov rbx,0x01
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
  mov rsi,0x80000B91 # type 2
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
END:
  mov rax,0x02
