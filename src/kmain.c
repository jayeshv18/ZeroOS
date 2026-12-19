char *fb = (char *) 0x000B8000;

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    fb[i] = c;
    fb[i + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_clear(void) {
    for (unsigned int i = 0; i < 80 * 25 * 2; i += 2) {
        fb_write_cell(i, ' ', 15, 0); /* White text (15) on black background (0) */
    }
}


int kmain(void) {
    /* C kernel code will go here */
    fb_clear();
    fb_write_cell(0, 'A', 2, 8);
    return 0;
}
