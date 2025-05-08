cmp rax,rbx
jne ERROR
// MOV_RAX_TYPE(TYPE_NONE)
cmp rax,rbx
je ERROR
// MOV_RAX_TYPE(TYPE_INT)
cmp rax,rbx
je INT
// MOV_RAX_TYPE(TYPE_STRING)
cmp rax,rbx
je STRING
// MOV_RAX_TYPE(TYPE_LIST)
cmp rax,rbx
je LIST
INT:
// get values in rcx and rbx
add rbx,rcx
jmp END
STRING:
// get values in rbx,rcx
xor rdx,rdx
add rdx,[rbx]
add rdx,[rcx]
add rdx,8
// malloc
mov [rax],rdx
mov rdx,rax
add rax,8

jmp END
LIST:
jmp END
ERROR:
mov rax,0x3c
mov rdi,0x1
syscall
END:
