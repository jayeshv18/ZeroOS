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

/*Standard PC serial port base I/O addresses*/
#define SERIAL_COM1_BASE 0x3F8 /* COM1 base port */
#define SERIAL_COM2_BASE 0x2F8
#define SERIAL_COM3_BASE 0x3E8
#define SERIAL_COM4_BASE 0x2E8

/* Register offsets relative to a COM base port.
 Register meaning depends on DLAB (bit 7 of line control register):
 DLAB = 0: +0 = TX/RX data, +1 = interrupt enable
 DLAB = 1: +0 = divisor latch low (DLL), +1 = divisor latch high (DLM)
 */
#define SERIAL_DATA_PORT(base)          ((base) + 0)
#define SERIAL_DIV_HIGH_PORT(base)      ((base) + 1)
#define SERIAL_FIFO_COMMAND_PORT(base)  ((base) + 2)
#define SERIAL_LINE_COMMAND_PORT(base)  ((base) + 3)
#define SERIAL_MODEM_COMMAND_PORT(base) ((base) + 4)
#define SERIAL_LINE_STATUS_PORT(base)   ((base) + 5)

/* Line control / FIFO / modem configuration values. */
#define SERIAL_LINE_ENABLE_DLAB 0x80 /* Enable Divisor Latch Access Bit */
#define SERIAL_LINE_8N1         0x03 /* 8 data bits, no parity, 1 stop bit, DLAB=0 */
#define SERIAL_FIFO_CLEAR_14    0xC7 /* Enable FIFO, clear RX/TX, 14-byte threshold */
#define SERIAL_MODEM_RTS_DTR    0x03 /* Assert RTS and DTR (polling mode, IRQs off) */
#define SERIAL_THRE_MASK        0x20 /* Bit 5: Transmitter Holding Register Empty */

/* Initialize UART baud rate, line format, FIFOs, and modem control pins. */
void serial_init(unsigned short com, unsigned short divisor);

/* Write len bytes from buf to COM port; returns number of bytes written. */
int serial_write(unsigned short com, const char *buf, unsigned int len);



#endif