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
  jne MISC_ERROR
  cmp rbx,0x01
  je INT
  cmp rbx,0x04
  je STRING
  cmp rbx,0x08
  je LIST
  jmp MISC_ERROR
INT:
  mov rax,rcx
  imul rdx
  mov rbx,rax
  mov rax,0x01
  jmp END
STRING:
  cmp rcx,0
  jnge VALUE_ERROR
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
STR_LOOP:
  cmp rcx,0
  je STR_LOOP_END
  sub rcx,1
  mov rdx,r10
  mov r8,[rdx]
  add rdx,8
STR_START:
  cmp r8,0
  je STR_LOOP
  mov r9b, [rdx]
  mov [rax],r9b
  sub r8,1
  add rax,1
  add rdx,1
  jmp STR_START
STR_LOOP_END:
  mov rax,0x04
  jmp END
LIST:
  cmp rcx,0
  jnge VALUE_ERROR
  mov rax,[rdx]
  mov r8,rdx
  mul rcx
  mov r10,rax
  mov r9,0x10
  mul r9
  mov rdx,r8
  mov rdi,rax
  add rdi,8
  push rcx
  push rdx
  push r10
  mov rax,0x800000ae
  call rax
  pop r8
  pop rdx
  pop rcx
  mov [rax],r8
  mov rbx,rax
  mov r10,rdx
  add rax,8
LST_LOOP:
  cmp rcx,0
  je LST_LOOP_END
  sub rcx,1
  mov rdx,r10
  mov r8,[rdx]
  add rdx,8
LST_START:
  cmp r8,0
  je LST_LOOP
  mov r9, [rdx]
  mov [rax],r9
  mov r9, [rdx+8]
  mov [rax+8],r9
  sub r8,1
  add rax,0x10
  add rdx,0x10
  jmp LST_START
LST_LOOP_END:
  mov rax,0x08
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
VALUE_ERROR:
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800007f5 # position
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000C04 # mismatched types
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000B79 # \n
  call rcx
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
