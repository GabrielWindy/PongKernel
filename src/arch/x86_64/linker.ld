/* Entry point */
ENTRY(_start)

SECTIONS
{
    /* Kernel starts at 1MB in physical memory */
    . = 1M;

    /* Multiboot header must be early in the file */
    .multiboot : ALIGN(4K)
    {
        *(.multiboot)
    }

    /* Read-only code and data */
    .text : ALIGN(4K)
    {
        *(.text)
    }

    .rodata : ALIGN(4K)
    {
        *(.rodata)
    }

    /* Read-write data (initialized) */
    .data : ALIGN(4K)
    {
        *(.data)
    }

    /* Read-write data (uninitialized) */
    .bss : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
    }
}