#include <stdlib.h>
#include <assert.h>
#include <stdio.h>



size_t
my_strlen ( const char* temp )
{
    assert( temp );

    size_t count = 0;

    while ( *( temp + count ) && *( temp + count ) != '?' )
        count++;

    return count;
}


void
skip_line ( void )
{
    int ch = 0;
    while ( ( ch = getchar() ) != '\n' && ch != EOF ) {}
}
