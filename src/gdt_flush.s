global gdt_flush

section .text
gdt_flush:
    mov eax, [esp + 4] ; Grab pointer to struct gdt_desc
    lgdt [eax]   ; Load GDTR register with limit + base

    mov ax, 0x10   ; Kernel data selector (entry 2 * 8)
    mov ds, ax     ; Reload data segment registers
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax  ; Reload stack segment register

    jmp 0x08:.flush  ; Far jump to reload CS with kernel code selector
.flush:
    ret