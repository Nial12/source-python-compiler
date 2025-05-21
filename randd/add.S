  cmp rax,rbx
  jne MISC_ERROR
  cmp rax,0x10
  je NONE_ERROR
  cmp rax,0x01
  je INT
  cmp rax,0x02
  je BOOL
  cmp rax,0x04
  je STRING
  cmp rax,0x08
  je LIST
INT:
  mov rbx,rdx
  add rbx,rcx
  jmp END
BOOL:
  mov rbx,rdx
  or rbx,rcx
  jmp END
STRING:
  mov r8,rcx
  mov rcx,rdx
  mov rdx,r8
  mov rbx,rdx
  mov rdx,[rbx]
  add rdx,[rcx]
  mov rdi,rdx
  add rdi,8
  push rbx
  push rcx
  push rdx
  mov rax,0x800000ae
  call rax
  pop rdx
  pop rcx
  pop rbx
  mov [rax],rdx
  mov rdx,rax
  add rax,8
  mov r8,[rbx]
  add rbx,8
STR1_START:
  cmp r8,0
  je STR1_END
  mov r9b, [rbx]
  mov [rax],r9b
  sub r8,1
  add rax,1
  add rbx,1
  jmp STR1_START
STR1_END:
  mov r8,[rcx]
  add rcx,8
STR2_START:
  cmp r8,0
  je STR2_END
  mov r9b, [rcx]
  mov [rax],r9b
  sub r8,1
  add rax,1
  add rcx,1
  jmp STR2_START
STR2_END:
  mov rax,0x04
  mov rbx,rdx
  jmp END
LIST:
  mov r8,rcx
  mov rcx,rdx
  mov rdx,r8
  mov rbx,rdx
  mov rdx,[rbx]
  add rdx,[rcx]
  mov rdi,rdx
  mov rax,0x10
  # xor rdi,rdi
  mul rdi
  mov rdx,rdi
  add rax,8
  mov rdi,rax
  push rbx
  push rcx
  push rdx
  mov rax,0x800000ae
  call rax
  pop rdx
  pop rcx
  pop rbx
  mov [rax],rdx
  mov rdx,rax
  add rax,8
  mov r8,[rbx]
  add rbx,8
LIST1_START:
  cmp r8,0
  je LIST1_END
  mov r9, [rbx]
  mov [rax],r9
  mov r9,[rbx+8]
  mov [rax+8],r9
  sub r8,1
  add rax,16
  add rbx,16
  jmp LIST1_START
LIST1_END:
  mov r8,[rcx]
  add rcx,8
LIST2_START:
  cmp r8,0
  je LIST2_END
  mov r9, [rcx]
  mov [rax],r9
  mov r9,[rcx+8]
  mov [rax+8],r9
  sub r8,1
  add rax,16
  add rcx,16
  jmp LIST2_START
LIST2_END:
  mov rax,0x08
  mov rbx,rdx
  jmp END
NONE_ERROR:
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800007f5 # position
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000844 # mismatched types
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
ADD_ERROR:
  mov rax,0x3c
  mov rdi,0x1
syscall
END:
