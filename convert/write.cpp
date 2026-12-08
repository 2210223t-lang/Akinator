#include <stdio.h>
#include <fcntl.h>
#include <limits.h>
#include <assert.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdlib.h>

#include "../akin_config.h"
#include "../debug/debug_utility.h"


static char filename[ PATH_MAX ] = "convert/akin.byn";



static void
write_tree ( node* node, int fd )
{
    assert( node );

    unsigned char metadata = 0;

    if ( !node->nope && !node->yup )
    {
        metadata = node->sentence_size;
        write( fd, &metadata, sizeof( metadata ) );
        write( fd, node->sentence, node->sentence_size );
    }
    else
    {
        metadata = 128 + node->sentence_size;
        write( fd, &metadata, sizeof( metadata ) );
        write( fd, node->sentence, node->sentence_size );
        write_tree( node->yup, fd );
        write_tree( node->nope, fd );
    }

}


static int
exit_write ( tree_man* tree, int fd, char* temp_file )
{
    assert( tree );
    assert( temp_file );

    check( rename( temp_file, filename ) + 1, "Failed to rename resulting file " );

    close( fd );

    munmap( tree->byn, tree->byn_size );

    return Success;
}


int
write_save ( tree_man* tree )
{
    assert( tree );

    //==============Initialization===============
    char temp_file[ PATH_MAX ] = "convert/akinator.XXXXXX";
    int fd = mkstemp( temp_file );

    check( fd + 1, "Failed to open file for writing " );

    write( fd, &tree->amount, SIGNATURE_SIZE );

    write_tree( tree->tree, fd );

    if ( exit_write( tree, fd, temp_file ) == Failure )
    {
        close( fd );
        return Failure;
    }
    return Success;
}

