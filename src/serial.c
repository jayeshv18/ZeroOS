#include "../include/serial.h"
#include "../include/io.h"

static void serial_configure_baud_rate(unsigned short com, unsigned short divisor) { /* sets speed */
    outb(SERIAL_LINE_COMMAND_PORT(com), SERIAL_LINE_ENABLE_DLAB);
    outb(SERIAL_DATA_PORT(com), (unsigned char)(divisor & 0x00FF)); /*low 8 bits goes to base + 0*/
    outb(SERIAL_DATA_PORT(com), (unsigned char)((divisor >> 8) & 0x00FF)); /*high 8 bits goes to base + 1 (DLM)*/
}

static void serial_configure_line(unsigned short com) { /*8N1 framing and clear DLAB so +0 returns to the data register*/
    outb(SERIAL_LINE_COMMAND_PORT(com), SERIAL_LINE_8N1); /* Sends 0x03 (8 data bits, no parity, 1 stop bit, DLAB disabled). */
}

 /*Enable FIFOs, flush stale RX/TX bytes, and set the trigger threshold.*/
static void serial_configure_buffers(unsigned short com) { /* Sends 0xC7 to the FIFO command port (com + 2) to enable and clear the 14-byte transmit/receive queues. */
    outb(SERIAL_FIFO_COMMAND_PORT(com), SERIAL_FIFO_CLEAR_14);
}

/*Assert DTR and RTS without enabling UART interrupts*/
static void serial_configure_modem(unsigned short com) { /* Sends 0x03 to the modem command port (com + 4) to signal Ready To Transmit (RTS) and Data Terminal Ready (DTR). */
    outb(SERIAL_MODEM_COMMAND_PORT(com), SERIAL_MODEM_RTS_DTR);
}

/*Return non-zero when the transmit holding register is ready for a byte*/
static int serial_is_transmit_fifo_empty(unsigned short com) { /* Uses inb(com + 5) and checks bit 5 (& 0x20) to verify the UART hardware buffer is ready before sending the next character.*/
    return inb(SERIAL_LINE_STATUS_PORT(com)) & SERIAL_THRE_MASK;
}

void serial_init(unsigned short com, unsigned short divisor) { /* Initialize the serial port with the given speed divisor */
    serial_configure_baud_rate(com, divisor);
    serial_configure_line(com);
    serial_configure_buffers(com);
    serial_configure_modem(com);
}

/*until THRE is set, then transmit a single byte*/
static void serial_write_byte(unsigned short com, char c) { /* Write a single byte to the serial port once the queue is ready */
    while (!serial_is_transmit_fifo_empty(com)) {
        /* Wait until the transmit buffer is empty */
    }
    outb(SERIAL_DATA_PORT(com), (unsigned char)c);
}

int serial_write(unsigned short com, const char *buf, unsigned int len) { /* Write a buffer of length 'len' to the serial port */
    for (unsigned int i = 0; i < len; i++) {
        serial_write_byte(com, buf[i]);
    }
    return (int)len;
}

