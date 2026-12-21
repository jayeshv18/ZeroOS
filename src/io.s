; Because C cannot execute x86 I/O instructions directly, you'll write a tiny assembly function outb that sends a byte to an I/O port (out dx, al).

global outb             ; make the label outb visible outside this file

; outb - send a byte to an I/O port
; stack: [esp + 8] the data byte
;        [esp + 4] the I/O port
;        [esp]     return address
outb:
    mov al, [esp + 8]   ; move the data to be sent into the al register
    mov dx, [esp + 4]   ; move the address of the I/O port into the dx register
    out dx, al          ; send the data to the I/O port
    ret                 ; return to the calling function
;Why dx and al? The x86 out instruction strictly requires the 16-bit port number to be in dx and the 8-bit data byte to be in al.