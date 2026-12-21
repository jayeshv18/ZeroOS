#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H
/* The write function writes the contents of the buffer buf of length len to the screen. The write function
should automatically advance the cursor after a character has been written and scroll the screen if necessary. */
int write(char *buf, unsigned int len );

#endif