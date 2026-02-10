bits 16
section .text
global _start

_start:
    ; Set up segments
    mov ax, 0x1000
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0xFFFF
    
    ; Call main kernel function
    call kernel_main
    
    ; Hang if we return
    cli
.hang:
    hlt
    jmp .hang

; External C function
extern kernel_main