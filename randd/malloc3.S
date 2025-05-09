# 11596
init:
xor    eax,eax
mov    rax,0xc
mov    rdi,0x0
syscall
mov    rax,rax
mov    QWORD PTR [rip+0x177],rax        # 4028 <heap_base>
mov    QWORD PTR [rip+0x178],rax        # 4020 <heap_end>
ret

_memcpy:
xor    eax,eax
cmp    edx,eax
jle    _memcpy+0x11
mov    cl,BYTE PTR [rsi+rax*1]
mov    BYTE PTR [rdi+rax*1],cl
inc    rax
jmp    _memcpy+0x2
ret

_malloc:
lea    eax,[rdi-0x1]
mov    ecx,0x400
push   r15
cdq
push   r14
idiv   ecx
push   r13
push   r12
push   rbp
push   rbx
xchg   r8d,eax
lea    r12d,[r8+0x1]
mov    ebp,DWORD PTR [rip+0x14c]        # 4018 <table_size>
mov    rdi,QWORD PTR [rip+0x13d]        # 4020 <heap_end>
xor    r9d,r9d
xor    ebx,ebx
cmp    ebp,r9d
jle    _malloc+0xa5
mov    rax,QWORD PTR [rdi+r9*1]
xor    esi,esi
bt     rax,rsi
jb     _malloc+0x93
lea    edx,[rbx+0x1]
cmp    r8d,ebx
jne    _malloc+0x97
push   0x8
lea    r10d,[rsi-0x7]
pop    r13
lea    r14d,[rsi-0x8]
push   0x1
pop    r15
mov    eax,r10d
lea    ecx,[r10+0x7]
dec    r10d
cdq
and    ecx,0x7
idiv   r13d
mov    edx,r15d
shl    edx,cl
movsxd rdx,edx
cdqe
add    rax,r9
or     QWORD PTR [rdi+rax*1],rdx
mov    eax,r14d
sub    eax,r10d
cmp    ebx,eax
jg     _malloc+0x56
lea    eax,[rsi+r9*8]
sub    eax,r12d
lea    edx,[rax+0x1]
cmp    eax,0xfffffffe
je     _malloc+0xa5
jmp    _malloc+0x107
xor    ebx,ebx
jmp    _malloc+0x99
mov    ebx,edx
inc    esi
cmp    esi,0x8
jne    _malloc+0x38
inc    r9
jmp    _malloc+0x2d
movsxd rax,ebp
lea    rax,[rdi+rax*1+0x2008]

mov    rdi,rax
mov    rax,0xc
syscall
mov    r11,rax
lea    rax,[rdi+0x2000]
mov    edx,ebp
mov    rsi,rdi
xchg   rdi,rax
call   _memcpy
mov    rdx,QWORD PTR [rip+0x8c]        # 4020 <heap_end>
movsxd rcx,DWORD PTR [rip+0x8d]        # 4018 <table_size>
lea    rax,[rdx+0x2000]
mov    QWORD PTR [rip+0x77],rax        # 4020 <heap_end>
mov    rax,rcx
and    QWORD PTR [rdx+rcx*1+0x2000],0x0

inc    eax
mov    DWORD PTR [rip+0x6b],eax        # 4018 <table_size>
jmp    _malloc+0x1b
movsxd rax,edx
pop    rbx
pop    rbp
shl    rax,0xa
pop    r12
add    rax,QWORD PTR [rip+0x44]        # 4028 <heap_base>
pop    r13
pop    r14
pop    r15
ret

_free:
sub    rdi,QWORD PTR [rip+0x36]        # 4028 <heap_base>
mov    ecx,0x2000
push   0x1
mov    rax,rdi
mov    rsi,QWORD PTR [rip+0x2d]        # 4020 <heap_end>
cqo
idiv   rcx
mov    ecx,0x400
xchg   r8,rax
xchg   rdi,rax
cqo
idiv   rcx
xchg   rdi,rax
pop    rax
and    edi,0x7
mov    ecx,edi
shl    eax,cl
cdqe
xor    QWORD PTR [rsi+r8*8],rax
ret
