# Multiboot Headers

.section .multiboot
.align 8

multiboot_header_start:
    .long 0xE85250D6
    .long 0
    .long multiboot_header_end - multiboot_header_start
    .long -(0xe85250d6 + 0 + (multiboot_header_end - multiboot_header_start))

    .word 0
    .word 0
    .long 8
multiboot_header_end:

.section .text

.global _start

_start:
    mov $stack_top, %esp

    push %ebx
    push %eax

    call kmain # Kernel Main function

    cli
1:  hlt
    jmp 1b

.section .bss
.align 16

stack_bottom:
    .skip 16384
stack_top:
