#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H

/* outb:
 sends the given data to the given I/O port. Defined in io.s
 */
void outb(unsigned short port, unsigned char data);

unsigned char inb(unsigned short port);
/* inb:
 reads the single byte data from a port
 */
#endif
