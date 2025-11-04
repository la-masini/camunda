#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
 
#ifndef HEXDUMP_COLS
#define HEXDUMP_COLS 16
#endif
 
void hexdumpline(void *mem, size_t len, size_t offset)
{
    size_t mod = len % HEXDUMP_COLS;
    size_t lim = len + (mod ? (HEXDUMP_COLS - mod) : 0);
    printf("0x%06x: ", offset);                        /* print offset */
    for ( size_t i = 0 ; i < lim ; ++i ) {
        /* ---- print hex data --------------------------------------- */
        if ( i < len )
            printf("%02x ", 0xFF & ((char*)mem)[i]);
        else             /* end of block, just aligning for ASCII dump */
            printf("   ");
        /* ---- print ASCII dump ------------------------------------- */
        if ( i % HEXDUMP_COLS == (HEXDUMP_COLS - 1) ) {
            for ( size_t j = i - (HEXDUMP_COLS - 1) ; j <= i ; j++ ) {
                if ( j >= len )   /* end of block, not really printing */
                    putchar(' ');
                else if ( isprint(((char*)mem)[j]) ) /* printable char */
                    putchar(0xFF & ((char*)mem)[j]);        
                else                                 /* other char     */
                    putchar('.');
            } /*f*/
            putchar('\n');
        } /*i*/
    } /*f*/
}

int dumpa(FILE * ifs)
{
    if ( ifs == NULL ) {
        printf("Open failed.");
        return EXIT_FAILURE;
    } /*i*/
    char buf[HEXDUMP_COLS+4];
    size_t n = fread( buf, sizeof(char), HEXDUMP_COLS, ifs );
    size_t offset = 0;
    while ( n == HEXDUMP_COLS ) {
        hexdumpline(buf, n, offset);
        n = fread( buf, sizeof(char), HEXDUMP_COLS, ifs );
        offset += HEXDUMP_COLS;
    } /*i*/
    if ( n > 0 )
        hexdumpline(buf, n, offset);
    fclose(ifs);
    return EXIT_SUCCESS;
}

int main()
{
    return dumpa(fopen("Asm-1.pdf", "rb"));
}
