init:
xor    eax,eax                                    
xor    edx,edx                                    
mov    rax,0xc                                    
mov    rdi,rdx                                    
syscall                                           
mov    rax,rax                                    
mov    QWORD PTR [rip+316],rax   
mov    QWORD PTR [rip+301],rax   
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
push   rbx                                        
cdq                                               
idiv   ecx                                        
xchg   r8d,eax                                    
lea    r10d,[r8+0x1]                              
mov    edi,DWORD PTR [rip+250]   
mov    rsi,QWORD PTR [rip+251]   
xor    eax,eax # j                                  
xor    ecx,ecx                                   
cmp    edi,eax                                    
jle    _malloc+0x5e                        
mov    r11,QWORD PTR [rsi+rax*1]                  
xor    edx,edx # i                                 
bt     r11,rdx                                    
jb     _malloc+0x4c                      
lea    ebx,[rcx+0x1]                              
cmp    r8d,ecx                                    
jne    _malloc+0x50                      

loop:
cmp r8d, 0
je end
dec r8d
end:

shl    eax,0x6                                    
sub    edx,r10d                                   
lea    edx,[rdx+rax*1+0x1]                        
cmp    edx,0xffffffff                             
je     _malloc+0x5e                        
jmp    _malloc+0xc8                        
xor    ecx,ecx                                    
jmp    _malloc+0x52                        
mov    ecx,ebx                                    
inc    edx                                        
cmp    edx,0x40                                   
jne    _malloc+0x2d                      
inc    rax                                        
jmp    _malloc+0x23                        
movsxd rax,edi                                    
lea    rax,[rsi+rax*1+0x10008]                    
.byte 0x90
mov    rdi,rax                                    
mov    rax,0xc                                    
syscall                                           
mov    r9,rax                                     
lea    rax,[rsi+0x10000]                          
mov    edx,edi                                    
xchg   rdi,rax                                    
call   _memcpy                          
movsxd rsi,DWORD PTR [rip+130]   
mov    rdx,QWORD PTR [rip+131]   
mov    rax,rcx
add    rdx,0x2000
and    QWORD PTR [rdx+rcx*1],0x0
.nops 18
add    eax,0x1                                    
mov    QWORD PTR [rip+92],rdx   
mov    DWORD PTR [rip+78],eax   
jmp    _malloc+0x12                     
movsxd rax,edx                                    
pop    rbx                                        
shl    rax,0xa                                    
add    rax,QWORD PTR [rip+74]   
ret                                               
                                                  
_free:
sub    rdi,QWORD PTR [rip+66]   
mov    ecx,0x10000                                
push   0x1                                        
mov    rax,rdi                                    
mov    rsi,QWORD PTR [rip+41]   
cqo                                               
idiv   rcx                                        
mov    ecx,0x400                                  
xchg   r8,rax                                     
xchg   rdi,rax                                    
cqo                                               
idiv   rcx                                        
xchg   rdi,rax                                    
pop    rax                                        
mov    ecx,edi                                    
shl    eax,cl                                     
cdqe                                              
xor    QWORD PTR [rsi+r8*8],rax                   
ret                                               

.byte 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
.byte 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
.byte 0x00,0x00,0x00,0x00
