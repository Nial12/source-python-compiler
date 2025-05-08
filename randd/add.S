// types in rax,rbx  ;  values in rcx,rdx
cmp rax,rbx
jne ERROR
mov rax,0x20// MOV_RAX_TYPE(TYPE_NONE)
cmp rax,rbx
je ERROR
mov rax,0x01// MOV_RAX_TYPE(TYPE_INT)
cmp rax,rbx
je INT
mov rax,0x02// MOV_RAX_TYPE(TYPE_BOOL)
cmp rax,rbx
je BOOL
mov rax,0x08// MOV_RAX_TYPE(TYPE_STRING)
cmp rax,rbx
je STRING
mov rax,0x10// MOV_RAX_TYPE(TYPE_LIST)
cmp rax,rbx
je LIST
INT:
mov rbx,rdx// get values in rcx and rbx
add rbx,rcx
jmp END
BOOL:
mov rbx,rdx// get values in rcx and rbx
or rbx,rcx
jmp END
STRING:
mov rbx,rdx// get values in rcx and rbx
mov rdx,[rbx]
add rdx,[rcx]
mov rdi,rdx
add rdi,8
// malloc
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
mov rax,0x08// MOV_RAX_TYPE(TYPE_STRING)
mov rbx,rdx
jmp END
LIST:
mov rbx,rdx// get values in rcx and rbx
mov rdx,[rbx]
add rdx,[rcx]
mov rdi,rdx
mov al,16
xor rdi,rdi
mul dil
add rdi,8
// malloc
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
mov rax,0x10// MOV_RAX_TYPE(TYPE_LSIT)
mov rbx,rdx
jmp END
ERROR:
mov rax,0x3c
mov rdi,0x1
syscall
END:
