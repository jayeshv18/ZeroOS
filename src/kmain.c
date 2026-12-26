#include "../include/gdt.h"
#include "../include/io.h"
#include "../include/serial.h"

static volatile char *const fb = (volatile char *)0x000B8000;

static void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    fb[i] = c;
    fb[i + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

static void fb_clear(void) {
    for (unsigned int i = 0; i < 80 * 25 * 2; i += 2) {
        fb_write_cell(i, ' ', 15, 0); /* White text (15) on black background (0) */
    }
}

static unsigned int kstrlen(const char *s) { /* string length without libc <string.h> (freestanding -nostdinc). */
    unsigned int len = 0U;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

int kmain(void) {
    const char *boot_msg = "ZeroOS: COM1 serial initialized\r\n";
    const char *boot_msg2 = "ZeroOS: GDT initialized\r\n";
    fb_clear();
    fb_write_cell(0, 'A', 2, 8);
    serial_init(SERIAL_COM1_BASE, 1U);
    serial_write(SERIAL_COM1_BASE, boot_msg, kstrlen(boot_msg));
    gdt_init();
    serial_write(SERIAL_COM1_BASE, boot_msg2, kstrlen(boot_msg2));

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
