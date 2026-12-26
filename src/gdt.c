#include "../include/gdt.h"

extern void gdt_flush(unsigned int ptr);;

/* gdt_table is the actual array of 8-byte segment descriptors in RAM (3 entries = 24 bytes total).
 * gdt_ptr is the 6-byte envelope (limit + base) that lgdt reads to load the CPU's internal GDTR register.
 */
static struct gdt_entry gdt[3];
static struct gdt_ptr gp;             /* 6-byte pointer for lgdt */

/* Fill one 8-byte segment entry in the table. */
static void gdt_set(unsigned int i,
                        unsigned int base,
                        unsigned int limit,
                        unsigned char access,
                        unsigned char flags) {
    /* Split the 32-bit base address across its three fields. */
    gdt[i].base_low = base & 0xFFFF;
    gdt[i].base_mid = (base >> 16) & 0xFF;
    gdt[i].base_high = (base >> 24) & 0xFF;

    /* Split the 20-bit limit: low 16 bits, then top 4 bits merged with flags. */
    gdt[i].limit_low = limit & 0xFFFF;
    gdt[i].flags_limit = ((limit >> 16) & 0x0F) | (flags & 0xF0);
    gdt[i].access = access;
}

void gdt_init(void) {
    /* Point gdt_ptr at our table and record last valid byte offset. */
    gdt_set(0, 0, 0, 0, 0);                 /* null */
    gdt_set(1, 0, 0xFFFFF, 0x9A, 0xCF);    /* code: 0x08 */
    gdt_set(2, 0, 0xFFFFF, 0x92, 0xCF);    /* data: 0x10 */

    gp.limit = sizeof(gdt) - 1;
    gp.base = (unsigned int)&gdt;

    gdt_flush((unsigned int)&gp);
}