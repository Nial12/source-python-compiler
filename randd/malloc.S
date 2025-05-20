
<init>:
    1149:	31 c0                	xor    eax,eax
    114b:	31 d2                	xor    edx,edx
    114d:	48 c7 c0 0c 00 00 00 	mov    rax,0xc
    1154:	48 89 d7             	mov    rdi,rdx
    1157:	0f 05                	syscall
    1159:	48 89 c0             	mov    rax,rax
  115c:	48 89 05 c5 2e 00 00 	mov    QWORD PTR [rip+0x2ec5+0x128e-0x4018],rax        # 4028 <heap_base>
    1163:	48 89 05 b6 2e 00 00 	mov    QWORD PTR [rip+0x2eb6+0x128e-0x4018],rax        # 4020 <heap_end>
    116a:	c3                   	ret

 <_memcpy>:
    116b:	31 c0                	xor    eax,eax
    116d:	39 c2                	cmp    edx,eax
    116f:	7e 0b jle    117c <_memcpy+0x11>
    1171:	8a 0c 06             	mov    cl,BYTE PTR [rsi+rax*1]
    1174:	88 0c 07             	mov    BYTE PTR [rdi+rax*1],cl
    1177:	48 ff c0             	inc    rax
    117a:	eb f1                	jmp    116d <_memcpy+0x2>
    117c:	c3                   	ret

 <_malloc>:
    117d:	8d 47 ff             	lea    eax,[rdi-0x1]
    1180:	b9 00 04 00 00       	mov    ecx,0x400
    1185:	53                   	push   rbx
    1186:	99                   	cdq
    1187:	f7 f9                	idiv   ecx
    1189:	41 90                	xchg   r8d,eax
    118b:	45 8d 50 01          	lea    r10d,[r8+0x1]
    118f:	8b 3d 83 2e 00 00    	mov    edi,DWORD PTR [rip+0x2e83+0x128e-0x4018]        # 4018 <table_size>
    1195:	48 8b 35 84 2e 00 00 	mov    rsi,QWORD PTR [rip+0x2e84+0x128e-0x4018]        # 4020 <heap_end>
    119c:	31 c0                	xor    eax,eax
    119e:	31 c9                	xor    ecx,ecx
    11a0:	39 c7                	cmp    edi,eax
    11a2:	7e 37                	jle    11db <_malloc+0x5e>
    11a4:	4c 8b 1c 06          	mov    r11,QWORD PTR [rsi+rax*1]
    11a8:	31 d2                	xor    edx,edx
    11aa:	49 0f a3 d3          	bt     r11,rdx
    11ae:	72 19                	jb     11c9 <_malloc+0x4c>
    11b0:	8d 59 01             	lea    ebx,[rcx+0x1]
    11b3:	41 39 c8             	cmp    r8d,ecx
    11b6:	75 15                	jne    11cd <_malloc+0x50>
    11b8:	c1 e0 06             	shl    eax,0x6
    11bb:	44 29 d2             	sub    edx,r10d
    11be:	8d 54 02 01          	lea    edx,[rdx+rax*1+0x1]
    11c2:	83 fa ff             	cmp    edx,0xffffffff
    11c5:	74 14                	je     11db <_malloc+0x5e>
    11c7:	eb 7c                	jmp    1245 <_malloc+0xc8>
    11c9:	31 c9                	xor    ecx,ecx
    11cb:	eb 02                	jmp    11cf <_malloc+0x52>
    11cd:	89 d9                	mov    ecx,ebx
    11cf:	ff c2                	inc    edx
    11d1:	83 fa 40             	cmp    edx,0x40
    11d4:	75 d4                	jne    11aa <_malloc+0x2d>
    11d6:	48 ff c0             	inc    rax
    11d9:	eb c5                	jmp    11a0 <_malloc+0x23>
    11db:	48 63 c7             	movsxd rax,edi
    11de:	48 8d 84 06 40 00 01 	lea    rax,[rsi+rax*1+0x10040]
    11e5:	00 
    11e6:	48 c7 c0 0c 00 00 00 	mov    rax,0xc
    11ed:	48 89 c7             	mov    rdi,rax
    11f0:	0f 05                	syscall
    11f2:	49 89 c1             	mov    r9,rax
    11f5:	48 8d 86 00 00 01 00 	lea    rax,[rsi+0x10000]
    11fc:	89 fa                	mov    edx,edi
    11fe:	48 97                	xchg   rdi,rax

   push rdx
   push rsi
   push rdi
   mov rdx, table_size
   mov rsi, heap_end
   mov rdi, rsi
   add rdi, 0x2000
   call _memcpy
   pop rdi
   pop rsi
   pop rdx

   

    1200:	e8 66 ff ff ff       	call   116b <_memcpy>
    1205:	48 63 35 0c 2e 00 00 	movsxd rsi,DWORD PTR [rip+0x2e0c+0x128e-0x4018]        # 4018 <table_size>
    120c:	48 8b 15 0d 2e 00 00 	mov    rdx,QWORD PTR [rip+0x2e0d+0x128e-0x4018]        # 4020 <heap_end>
    1213:	31 c9                	xor    ecx,ecx
    1215:	48 89 f0             	mov    rax,rsi
    1218:	48 01 d6             	add    rsi,rdx
    121b:	48 83 24 0e 00       	and    QWORD PTR [rsi+rcx*1],0x0
    1220:	48 ff c1             	inc    rcx
    1223:	48 83 f9 08          	cmp    rcx,0x8
    1227:	75 f2                	jne    121b <_malloc+0x9e>
    1229:	48 81 c2 00 00 01 00 	add    rdx,0x10000
    1230:	83 c0 08             	add    eax,0x8
    1233:	48 89 15 e6 2d 00 00 	mov    QWORD PTR [rip+0x2de6+0x128e-0x4018],rdx        # 4020 <heap_end>
    123a:	89 05 d8 2d 00 00    	mov    DWORD PTR [rip+0x2dd8+0x128e-0x4018],eax        # 4018 <table_size>
    1240:	e9 4a ff ff ff       	jmp    118f <_malloc+0x12>
    1245:	48 63 c2             	movsxd rax,edx
    1248:	5b                   	pop    rbx
    1249:	48 c1 e0 0a          	shl    rax,0xa
    124d:	48 03 05 d4 2d 00 00 	add    rax,QWORD PTR [rip+0x2dd4+0x128e-0x4018]        # 4028 <heap_base>
    1254:	c3                   	ret

 <_free>:
    1255:	48 2b 3d cc 2d 00 00 	sub    rdi,QWORD PTR [rip+0x2dcc+0x128e-0x4018]        # 4028 <heap_base>
    125c:	b9 00 00 01 00       	mov    ecx,0x10000
    1261:	6a 01                	push   0x1
    1263:	48 89 f8             	mov    rax,rdi
    1266:	48 8b 35 b3 2d 00 00 	mov    rsi,QWORD PTR [rip+0x2db3+0x128e-0x4018]        # 4020 <heap_end>
    126d:	48 99                	cqo
    126f:	48 f7 f9             	idiv   rcx
    1272:	b9 00 04 00 00       	mov    ecx,0x400
    1277:	49 90                	xchg   r8,rax
    1279:	48 97                	xchg   rdi,rax
    127b:	48 99                	cqo
    127d:	48 f7 f9             	idiv   rcx
    1280:	48 97                	xchg   rdi,rax
    1282:	58                   	pop    rax
    1283:	89 f9                	mov    ecx,edi
    1285:	d3 e0                	shl    eax,cl
    1287:	48 98                	cdqe
    1289:	4a 31 04 c6          	xor    QWORD PTR [rsi+r8*8],rax
    128d:	c3                   	ret
