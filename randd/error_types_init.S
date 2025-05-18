  mov r8,0x80000b82
START:
  cmp rax,0x01
  je INT
  cmp rax,0x02
  je BOOl
  cmp rax,0x04
  je STR
  cmp rax,0x08
  je LIST
  cmp rax,0x10
  je NONE
  jmp UNKNOWN
INT:
  mov QWORD PTR [r8],7
  mov BYTE PTR [r8+8],0x69
  mov BYTE PTR [r8+9],0x6E
  mov BYTE PTR [r8+10],0x74
  mov BYTE PTR [r8+11],0x65
  mov BYTE PTR [r8+12],0x67
  mov BYTE PTR [r8+13],0x65
  mov BYTE PTR [r8+14],0x72 
  jmp OTHER
BOOL:
  mov QWORD PTR [r8],7
  mov BYTE PTR [r8+8],0x62
  mov BYTE PTR [r8+9],0x6F
  mov BYTE PTR [r8+10],0x6F
  mov BYTE PTR [r8+11],0x6C
  mov BYTE PTR [r8+12],0x65
  mov BYTE PTR [r8+13],0x61
  mov BYTE PTR [r8+14],0x6E 
  jmp OTHER
STR:
  mov QWORD PTR [r8],6
  mov BYTE PTR [r8+8],0x73
  mov BYTE PTR [r8+9],0x74
  mov BYTE PTR [r8+10],0x72
  mov BYTE PTR [r8+11],0x69
  mov BYTE PTR [r8+12],0x6E
  mov BYTE PTR [r8+13],0x67
  jmp OTHER
LIST:
  mov QWORD PTR [r8],4
  mov BYTE PTR [r8+8],0x6C
  mov BYTE PTR [r8+9],0x69
  mov BYTE PTR [r8+10],0x73
  mov BYTE PTR [r8+11],0x74
  jmp OTHER
NONE:
  mov QWORD PTR [r8],4
  mov BYTE PTR [r8+8],0x6E
  mov BYTE PTR [r8+9],0x6F
  mov BYTE PTR [r8+10],0x6E
  mov BYTE PTR [r8+11],0x65
  jmp OTHER
UNKNOWN:
  mov QWORD PTR [r8],7
  mov BYTE PTR [r8+8],0x75 
  mov BYTE PTR [r8+9],0x6E
  mov BYTE PTR [r8+10],0x6B
  mov BYTE PTR [r8+11],0x6E
  mov BYTE PTR [r8+12],0x6F
  mov BYTE PTR [r8+13],0x77
  mov BYTE PTR [r8+14],0x6E
  jmp OTHER
OTHER:
  mov r9,0x80000b82
  cmp r8,r9
  jne END
  mov r8,0x80000B5D
  mov r10,rax
  mov rax,rbx
  jmp START
END:
  mov rax,r10
