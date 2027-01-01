bits 32
section .text


; Self-contained position-independent smoke-test code copied into a user page.
global _user_start
global _user_end
_user_start:
    call .address
.address:
    pop ebx
    add ebx, user_msg - .address
    xor eax, eax
    int 0x80
    mov eax, 1
    int 0x80
.hang:
    jmp .hang
user_msg: db '[SYS] hello from ring 3', 10, 0
_user_end:

extern _g_syscall_ret_esp
extern _g_syscall_ret_eip

global _launch_ring3
_launch_ring3:
    ; Ring-3 code must use ring-3 data selectors: iretd does not reload
    ; DS/ES/FS/GS, and entering a compiler-generated program with kernel
    ; data selectors would #GP on its first memory access.
    ; Preserve the C calling convention across SYS_EXIT.
    push ebp
    push ebx
    push esi
    push edi
    mov dword [_g_syscall_ret_eip], .resume
    mov [_g_syscall_ret_esp], esp
    mov eax, [esp + 20]
    mov ecx, [esp + 24]

    push eax
    mov ax, 0x20 | 3
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    pop eax

    push 0x20 | 3               
    push ecx                    
    pushfd                     
    pop ebx
    or ebx, 0x200              
    push ebx
    push 0x18 | 3              
    push eax                   

    iretd                       

.resume:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    pop edi
    pop esi
    pop ebx
    pop ebp
    ret
