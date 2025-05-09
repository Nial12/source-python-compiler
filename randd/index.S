  cmp rax,0x10
  jne ERROR
  cmp rbx,0x01
  jne ERROR
  cmp [rcx],rdx
  jnge ERROR
  add rcx,8
  
  jmp END
ERROR:
END:
