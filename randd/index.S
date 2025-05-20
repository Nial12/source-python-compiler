  cmp rax,0x08
  jne LIST_ERROR
  cmp rbx,0x01
  jne INT_ERROR
  cmp [rcx],rdx
  jnge SIZE_ERROR
  add rcx,8
  mov rax,rdx
  mov r8,0x10
  mul r8
  add rcx,rax
  mov rax,[rcx]
  mov rbx,[rcx+8]
  jmp END
LIST_ERROR:
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800007f5 # position
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000BBC # :
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000915 # index value of type
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000b82 # type 1
  call rcx
  mov rcx,0x800006F0
  mov rdi,0x04
  mov rsi,0x80000B79 # \n
  call rcx
  mov rax,0x3c
  mov rdi,0x1
  syscall
INT_ERROR:
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800007f5 # position
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000BBC # :
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x8000094A # index list using value of type
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000B91 # type 2
  call rcx
  mov rcx,0x800006F0
  mov rdi,0x04
  mov rsi,0x80000B79 # \n
  call rcx
  mov rax,0x3c
  mov rdi,0x1
  syscall
SIZE_ERROR:
  push rdx
  push rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x800007f5 # position
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000BBC # :
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x8000098E # index list of size
  call rcx
  mov rdi,0x01
  pop rcx
  mov rsi,[rcx] # list size
  mov rcx,0x8000072F
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000BA0 # with integer value 
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x01
  pop rdx
  mov rsi,rdx # index
  call rcx
  mov rcx,0x8000072F
  mov rdi,0x04
  mov rsi,0x80000B79 # \n
  call rcx
  mov rax,0x3c
  mov rdi,0x1
  syscall
END:
