[BITS 32]

MB_MAGIC        equ 0x1BADB002
MB_ALIGN        equ 1 << 0
MB_MEMINFO      equ 1 << 1
MB_VIDMODE      equ 1 << 2
MB_FLAGS        equ MB_ALIGN | MB_MEMINFO | MB_VIDMODE
MB_CHECKSUM     equ -(MB_MAGIC + MB_FLAGS)

section .multiboot
align 4
    dd MB_MAGIC
    dd MB_FLAGS
    dd MB_CHECKSUM
    dd 0, 0, 0, 0, 0
    dd 0
    dd 800
    dd 600
    dd 32

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .text
global _start
extern kernel_main

_start:
    mov esp, stack_top
    push ebx
    call kernel_main

.hang:
    cli
    hlt
    jmp .hang
