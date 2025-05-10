  cmp rax,rbx
  jne FALSE
  cmp rax,0x04
  je STR
  cmp rcx,rdx
  je TRUE
  jmp FALSE
STR:
  mov rax,[rcx]
  add rcx,8
  mov rbx,[rdx]
  add rdx,8
  cmp rax,rbx
  jne FALSE
LOOP:
  cmp rax,0x00
  je TRUE
  mov r8b,[rdx]
  cmp [rcx],r8b
  jne FALSE
  add rcx,1
  add rdx,1
  sub rax,1
  jmp LOOP
TRUE:
  mov rbx,0x01
  jmp END
FALSE:
  mov rbx,0x00
END:
  mov rax,0x02
