#include "../include/serial.h"
#include "../include/io.h"

/* I/O port offsets relative to the COM base port */
#define SERIAL_DATA_PORT(base) (base) /*Sends the high & low 8 bits of the 16-bit divisor.*/
#define SERIAL_FIFO_COMMAND_PORT(base) (base + 2)
#define SERIAL_LINE_COMMAND_PORT(base) (base + 3) /*Turns on DLAB (Bit 7 = 1), switching the serial chip into speed-configuration mode.*/
#define SERIAL_MODEM_COMMAND_PORT(base) (base + 4)
#define SERIAL_LINE_STATUS_PORT(base) (base + 5)

/* Enable DLAB (Divisor Latch Access Bit) to set the baud rate */
#define SERIAL_LINE_ENABLE_DLAB 0x80 /*Tells the serial port to expect first the highest 8 bits on the data port, then the lowest 8 bits will follow*/

static void serial_configure_baud_rate(unsigned short com, unsigned short divisor) { /* sets speed */
    outb(SERIAL_LINE_COMMAND_PORT(com), SERIAL_LINE_ENABLE_DLAB);
    outb(SERIAL_DATA_PORT(com), (divisor >> 8) & 0x00FF); /*high 8 bits*/
    outb(SERIAL_DATA_PORT(com), divisor & 0x00FF); /*low 8 bits*/
}

static void serial_configure_line(unsigned short com) {
    outb(SERIAL_LINE_COMMAND_PORT(com), 0x03); /* Sends 0x03 (8 data bits, no parity, 1 stop bit, DLAB disabled). */
}

static void serial_configure_buffers(unsigned short com) { /* Sends 0xC7 to the FIFO command port (com + 2) to enable and clear the 14-byte transmit/receive queues. */
    outb(SERIAL_FIFO_COMMAND_PORT(com), 0xC7);
}

static void serial_configure_modem(unsigned short com) { /* Sends 0x03 to the modem command port (com + 4) to signal Ready To Transmit (RTS) and Data Terminal Ready (DTR). */
    outb(SERIAL_MODEM_COMMAND_PORT(com), 0x03);
}

static int serial_is_transmit_fifo_empty(unsigned short com) { /* Uses inb(com + 5) and checks bit 5 (& 0x20) to verify the UART hardware buffer is ready before sending the next character.*/
    return inb(SERIAL_LINE_STATUS_PORT(com)) & 0x20;
}

void serial_init(unsigned short com, unsigned short divisor) { /* Initialize the serial port with the given speed divisor */
    serial_configure_baud_rate(com, divisor);
    serial_configure_line(com);
    serial_configure_buffers(com);
    serial_configure_modem(com);
}

static void serial_write_byte(unsigned short com, char c) { /* Write a single byte to the serial port once the queue is ready */
    while (!serial_is_transmit_fifo_empty(com)) {
        /* Wait until the transmit buffer is empty */
    }
    outb(SERIAL_DATA_PORT(com), c);
}

int serial_write(unsigned short com, char *buf, unsigned int len) { /* Write a buffer of length 'len' to the serial port */
    for (unsigned int i = 0; i < len; i++) {
        serial_write_byte(com, buf[i]);
    }
    return len;
}

