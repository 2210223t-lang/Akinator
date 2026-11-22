#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>


int
main()
{
    int desc = open( "convert/akin.byn", O_WRONLY );

    int count = 3;
    write( desc, &count, sizeof( int ) );

    char q[ 100 ] = "It is a human?";
    unsigned char q1 = 128 + strlen( q );
    write( desc, &q1, sizeof( q1 ) );
    write( desc, q, strlen( q ) );

    char a[ 100 ] = "Vitalya";
    unsigned char a1 = strlen( a );
    write( desc, &a1, sizeof( a1 ) );
    write( desc, a, strlen( a ) );

    char b[ 100 ] = "Poltorashka";
    unsigned char b1 = strlen( b );
    write( desc, &b1, sizeof( b1 ) );
    write( desc, b, strlen( b ) );

    close( desc );
}
