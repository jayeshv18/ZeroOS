/* GDTR (Global Descriptor Table Register) is the CPU's internal pointer register that tells x86 hardware where GDT lives in memory and how big it is */
/* the 6-byte struct (gdt_ptr) is just the memory envelope handing to lgdt to load that register. */
/* lgdt instruction takes a memory operand pointing to a 48-bit (6-byte) descriptor, not a raw C pointer and not two 32-bit integers
 * lgdt takes the 48-bit (6-byte) GDTR operand (16-bit byte limit + 32-bit GDT base address) and loads the CPU's internal GDTR register.
 * Segment registers (CS, DS, SS, ES, FS, GS) hold a 16-bit segment selector (13-bit index into the GDT/LDT + TI bit + 2-bit RPL). */

/* CPU does not re-read RAM on every memory access. When load a segment register (e.g., mov ds, ax or a far jump for CS),
 * x86 looks up the 8-byte descriptor in the GDT using that selector and caches the decoded base, limit, and access rights inside a hidden descriptor shadow cache attached to that segment register.
 * Later memory accesses use that cached descriptor rather than hitting the GDT every time. */

#ifndef GDT_H
#define GDT_H

#define GDT_NULL_SELECTOR 0x00U
#define GDT_CODE_SELECTOR 0x08U
#define GDT_DATA_SELECTOR 0x10U

struct gdt_ptr {
    unsigned short limit; /* 16 bits: sizeof(table) - 1 */
    unsigned int   base;  /* 32 bits: linear address of GDT */
} __attribute__((packed));

struct gdt_entry {
    unsigned short limit_low;
    unsigned short base_low;
    unsigned char  base_middle;
    unsigned char  access;
    unsigned char  granularity;
    unsigned char  base_high;
} __attribute__((packed));

/* Install ZeroOS's flat 32-bit ring-0 GDT and reload segment registers. */
void gdt_init(void);

#endif