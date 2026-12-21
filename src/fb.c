#include "../include/io.h"

/* The I/O ports */
#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT 0x3D5

/* 0x3D4 and 0x3D5 are I/O port addresses, but they serve two distinct roles on the VGA controller.
 * the VGA hardware as having dozens of internal settings : 0x3D4 • send a command number here first to tell the VGA card which internal register you want to talk to (for example, 14 selects the cursor's high-byte register, and 15 selects the cursor's low-byte register).
 * 0x3D5 : Once selected a register via 0x3D4, you send the actual data value (the 8-bit piece of the cursor's screen position) to 0x3D5.
 * each I/O port transfer only sends 1 byte (8 bits) at a time, and a screen position (0 to 1999) requires 2 bytes (16 bits), moving the cursor takes two back-to-back outb pairs.
 */

/* The I/O port commands */
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND 15

/* fb_move_cursor: moves the cursor of the framebuffer to the given position*/
void fb_move_cursor(unsigned short position) {
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, ((position >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, (position & 0x00FF));
}