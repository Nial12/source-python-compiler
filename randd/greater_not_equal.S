  cmp rax,rbx
  jne ERROR
  cmp rax,0x01
  je INT
  cmp rax,0x04
  je STR
  jmp ERROR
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
  mov rbx,0x00
  jmp END
TRUE:
  mov rbx,0x01
  jmp END
ERROR:
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
  mov rax,0x02
