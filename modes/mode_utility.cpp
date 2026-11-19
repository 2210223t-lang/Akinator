#include <stdlib.h>
#include <assert.h>



size_t
my_strlen ( const char* temp )
{
    assert( temp );

    size_t count = 0;

    while ( *( temp + count ) || *( temp + count ) != '?' )
        count++;

    return count;
}
