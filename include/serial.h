#ifndef SERIAL_H
#define SERIAL_H
/* The I/O ports
* All the I/O ports are calculated relative to the data port. This is because all serial ports (COM1, COM2, COM3, COM4) have their ports in the same
* order, but they start at different values.  PC can have up to four serial ports (COM1 at 0x3F8, COM2 at 0x2F8, COM3 at 0x3E8, COM4 at 0x2E8).
* Every COM port uses the exact same 6 registers in the same relative order. Instead of hardcoding ports for COM1,
* these macros calculate each register's address by adding an offset (+0 to +5) to whatever base address passed in.
*/

/* The serial port (COM1) gives kernel a "backdoor" logging channel
 * VGA framebuffer only holds 25 lines of text, and once it scrolls off the top, it's gone. Serial output logs directly into host terminal (or a .log file) so can scroll back,
 * copy-paste, and inspect debug messages even if the OS crashes or triple-faults.
 *
 * First the speed for sending data will be set. The serial port has an internal clock that runs at 115200 Hz.
* divisor is a 16 bit number but we can only send 8 bits at a time. We must therefore send an instruction telling the serial port to first expect the highest 8 bits,
* then the lowest 8 bits. This is done by sending 0x80 to the line command port.
 */


#define SERIAL_COM1_BASE 0x3F8 /* COM1 base port */




#endif