; Because C cannot execute x86 I/O instructions directly, you'll write a tiny assembly function outb that sends a byte to an I/O port (out dx, al).

global outb ; make the label outb visible outside this file
global inb

; outb - send a byte to an I/O port
; stack: [esp + 8] the data byte
;        [esp + 4] the I/O port
;        [esp] return address
;out instruction writes a byte, word, or doubleword from a CPU register (al, ax, or eax) to a hardware I/O port address (dx or an 8-bit immediate).


outb:
    mov al, [esp + 8]   ; move the data to be sent into the al register
    mov dx, [esp + 4]   ; move the address of the I/O port into the dx register
    out dx, al          ; send the data to the I/O port
    ret                 ; return to the calling function
;Why dx and al? The x86 out instruction strictly requires the 16-bit port number to be in dx and the 8-bit data byte to be in al.


; inb - returns a byte from the given I/O port
; stack: [esp + 4] the address of the I/O port
;        [esp]  return address
;inb is used to read a single byte (8 bits) from a hardware I/O port into the AL register.
inb:
    xor eax, eax ; clear upper 24 bits of eax so return value is clean
    mov dx, [esp + 4]  ;move the address of the I/O port to the dx register
    in al,dx  ;read a byte from the I/O port and store it in the al register
    ret  ;return the read byte (stored in al) to the calling function