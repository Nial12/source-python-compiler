; 0000000000000000 <init>:
31 c0                ;	xor    eax,eax
31 d2                ;	xor    edx,edx
48 c7 c0 0c 00 00 00 ;	mov    rax,0xc
48 89 d7             ;	mov    rdi,rdx
0f 05                ;	syscall
48 89 c0             ;	mov    rax,rax
48 89 05 00 00 00 00 ;	mov    QWORD PTR [rip+0x0],rax        # 1a <init+0x1a>
48 89 05 00 00 00 00 ;	mov    QWORD PTR [rip+0x0],rax        # 21 <init+0x21>
c3                   ;	ret

; 0000000000000022 <_memcpy>:
31 c0                ;	xor    eax,eax
39 c2                ;	cmp    edx,eax
7e 0b                ;	jle    33 <_memcpy+0x11>
8a 0c 06             ;	mov    cl,BYTE PTR [rsi+rax*1]
88 0c 07             ;	mov    BYTE PTR [rdi+rax*1],cl
48 ff c0             ;	inc    rax
eb f1                ;	jmp    24 <_memcpy+0x2>
c3                   ;	ret

; 0000000000000034 <_malloc>:
8d 47 ff             ;	lea    eax,[rdi-0x1]
b9 00 04 00 00       ;	mov    ecx,0x400
41 54                ;	push   r12
99                   ;	cdq
55                   ;	push   rbp
f7 f9                ;	idiv   ecx
53                   ;	push   rbx
41 90                ;	xchg   r8d,eax
45 89 c3             ;	mov    r11d,r8d
44 8b 15 00 00 00 00 ;	mov    r10d,DWORD PTR [rip+0x0]        # 4f <_malloc+0x1b>
6a ff                ;	push   0xffffffffffffffff
31 ff                ;	xor    edi,edi
48 8b 35 00 00 00 00 ;	mov    rsi,QWORD PTR [rip+0x0]        # 5a <_malloc+0x26>
41 f7 db             ;	neg    r11d
5a                   ;	pop    rdx
31 c0                ;	xor    eax,eax
41 39 fa             ;	cmp    r10d,edi
7e 38                ;	jle    9d <_malloc+0x69>
48 8b 2c 3e          ;	mov    rbp,QWORD PTR [rsi+rdi*1]
89 c3                ;	mov    ebx,eax
31 c9                ;	xor    ecx,ecx
45 8d 63 ff          ;	lea    r12d,[r11-0x1]
48 0f a3 cd          ;	bt     rbp,rcx
72 10                ;	jb     87 <_malloc+0x53>
ff c0                ;	inc    eax
41 39 d8             ;	cmp    r8d,ebx
75 0b                ;	jne    89 <_malloc+0x55>
41 8d 14 0c          ;	lea    edx,[r12+rcx*1]
48 63 d2             ;	movsxd rdx,edx
eb 02                ;	jmp    89 <_malloc+0x55>
31 c0                ;	xor    eax,eax
ff c1                ;	inc    ecx
83 f9 40             ;	cmp    ecx,0x40
74 04                ;	je     94 <_malloc+0x60>
89 c3                ;	mov    ebx,eax
eb dd                ;	jmp    71 <_malloc+0x3d>
48 ff c7             ;	inc    rdi
41 83 c3 40          ;	add    r11d,0x40
eb c3                ;	jmp    60 <_malloc+0x2c>
48 83 fa ff          ;	cmp    rdx,0xffffffffffffffff
75 40                ;	jne    e3 <_malloc+0xaf>
49 63 c2             ;	movsxd rax,r10d
48 8d 84 06 08 00 01 ;	lea    rax,[rsi+rax*1+0x10008]
00                   ;
48 c7 c0 0c 00 00 00 ;	mov    rax,0xc
48 89 c7             ;	mov    rdi,rax
0f 05                ;	syscall
49 89 c1             ;	mov    r9,rax
48 8d be 00 00 01 00 ;	lea    rdi,[rsi+0x10000]
44 89 d2             ;	mov    edx,r10d
e8 56 ff ff ff       ;	call   22 
83 05 00 00 00 00 08 ;	add    DWORD PTR [rip+0x0],0x8        # d3 <_malloc+0x9f>
48 81 05 00 00 00 00 ;	add    QWORD PTR [rip+0x0],0x10000        # de <_malloc+0xaa>
00 00 01 00          ;
e9 62 ff ff ff       ;	jmp    45 <_malloc+0x11>
48 92                ;	xchg   rdx,rax
5b                   ;	pop    rbx
5d                   ;	pop    rbp
48 c1 e0 0a          ;	shl    rax,0xa
41 5c                ;	pop    r12
48 03 05 00 00 00 00 ;	add    rax,QWORD PTR [rip+0x0]        # f4 <_malloc+0xc0>
c3                   ;	ret

; 00000000000000f5 <_free>:
48 2b 3d 00 00 00 00 ;	sub    rdi,QWORD PTR [rip+0x0]        # fc <_free+0x7>
b9 00 00 01 00       ;	mov    ecx,0x10000
6a 01                ;	push   0x1
48 89 f8             ;	mov    rax,rdi
48 8b 35 00 00 00 00 ;	mov    rsi,QWORD PTR [rip+0x0]        # 10d <_free+0x18>
48 99                ;	cqo
48 f7 f9             ;	idiv   rcx
b9 00 04 00 00       ;	mov    ecx,0x400
49 90                ;	xchg   r8,rax
48 97                ;	xchg   rdi,rax
48 99                ;	cqo
48 f7 f9             ;	idiv   rcx
48 97                ;	xchg   rdi,rax
58                   ;	pop    rax
89 f9                ;	mov    ecx,edi
d3 e0                ;	shl    eax,cl
48 98                ;	cdqe
4a 31 04 c6          ;	xor    QWORD PTR [rsi+r8*8],rax
c3                   ;	ret
