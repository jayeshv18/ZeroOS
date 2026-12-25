#include "../include/gdt.h"

#define GDT_COUNT 3U

extern void gdt_flush(unsigned int desc_addr);

/* gdt_table is the actual array of 8-byte segment descriptors in RAM (3 entries = 24 bytes total).
 * gdt_ptr is the 6-byte envelope (limit + base) that lgdt reads to load the CPU's internal GDTR register.
 */
static struct gdt_seg  gdt_table[GDT_COUNT]; /* The actual segment table */
static struct gdt_desc gdt_ptr;               /* 6-byte pointer for lgdt */

/*Make sure struct sizes match x86 hardware expectations.*/
_Static_assert(sizeof(struct gdt_desc) == 6U, "gdt_desc must be 6 bytes");
_Static_assert(sizeof(struct gdt_seg) == 8U, "gdt_seg must be 8 bytes");

/* Fill one 8-byte segment entry in the table. */
static void gdt_set_seg(unsigned int i,
                        unsigned int base,
                        unsigned int limit,
                        unsigned char access,
                        unsigned char flags) {
    /* Split the 32-bit base address across its three fields. */
    gdt_table[i].base_low  = (unsigned short)(base & 0xFFFFU);
    gdt_table[i].base_mid  = (unsigned char)((base >> 16) & 0xFFU);
    gdt_table[i].base_high = (unsigned char)((base >> 24) & 0xFFU);

    /* Split the 20-bit limit: low 16 bits, then top 4 bits merged with flags. */
    gdt_table[i].limit_low   = (unsigned short)(limit & 0xFFFFU);
    gdt_table[i].flags_limit = (unsigned char)(((limit >> 16) & 0x0FU) | (flags & 0xF0U));

    gdt_table[i].access = access;
}

void gdt_init(void) {
    /* Point gdt_ptr at our table and record last valid byte offset. */
    gdt_ptr.limit = (unsigned short)(sizeof(gdt_table) - 1U);
    gdt_ptr.base  = (unsigned int)&gdt_table[0];

    gdt_set_seg(0U, 0U, 0U, 0U, 0U);          /* 0x00: Null segment (required) */
    gdt_set_seg(1U, 0U, 0xFFFFFU, 0x9AU, 0xCFU); /* 0x08: Kernel code (flat 4 GB) */
    gdt_set_seg(2U, 0U, 0xFFFFFU, 0x92U, 0xCFU); /* 0x10: Kernel data (flat 4 GB) */

    gdt_flush((unsigned int)&gdt_ptr);
}