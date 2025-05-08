  cmp rbx,0x01
  jne AFTER_INT_MOVE
  mov r8,rax
  mov r9,rcx
  mov rax,rbx
  mov rcx,rdx
  mov rbx,r8
  mov rdx,r9
AFTER_INT_MOVE:
  cmp rax,0x01
  je FIRST_INT
FIRST_INT:
  cmp rbx,0x01
  je INT
  cmp rbx,0x08
  je STRING
  jmp ERROR
INT:
  mov rax,rcx
  imul rdx
  mov rbx,rax
  mov rax,0x01
  jmp END
STRING:
  cmp rcx,0
  jnge ERROR
  mov rax,[rdx]
  mov r8,rdx
  imul rcx
  mov rdx,r8
  mov rdi,rax
  mov r8,rax
  add rdi,8
  push rcx
  push rdx
  push r8
  mov rax,0x800000ae
  call rax
  pop r8
  pop rdx
  pop rcx
  mov [rax],r8
  mov rbx,rax
  mov r10,rdx
  add rax,8
LOOP:
  cmp rcx,0
  je LOOP_END
  sub rcx,1
  mov rdx,r10
  mov r8,[rdx]
  add rdx,8
STR_START:
  cmp r8,0
  je LOOP
  mov r9b, [rdx]
  mov [rax],r9b
  sub r8,1
  add rax,1
  add rdx,1
  jmp STR_START
LOOP_END:
  mov rax,0x08
  jmp END
ERROR:
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
