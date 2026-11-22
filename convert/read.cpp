#include <cstddef>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <assert.h>

// #include "../debug/log.h"
#include "../akin_config.h"
#include "../debug/debug_utility.h"


static char filename[ PATH_MAX ] = "convert/akin.byn";



static size_t
Getsize( int fd )
{
    struct stat buf = {};

    fstat( fd, &buf );

    return buf.st_size;
}


static int
read_elem ( char* data, int* offset, node* cell, int cell_offset )
{
    assert( data );
    assert( cell );
    assert( offset );

    node* current_cell = cell + cell_offset;
    int temp = 0;
    bool type = *( ( unsigned char* ) data + *offset ) & 128; //< true if node, false if leave

    unsigned short length = *( ( unsigned char* ) data + ( *offset )++ ) - type * 128;

    current_cell->sentence_size = length;
    current_cell->sentence = data + *offset;
    cell_offset++;
    *offset += length;

    if ( type ) //< if node
    {
        current_cell->yup = cell + cell_offset;
        temp = read_elem( data, offset, cell, cell_offset );
        if ( temp == Failure )
            return Failure;
        cell_offset = temp;

        current_cell->nope = cell + cell_offset;
        temp = read_elem( data, offset, cell, cell_offset );
        if ( temp == Failure )
            return Failure;
        cell_offset = temp;

        return cell_offset;
    }
    else
    {
        current_cell->nope = NULL;
        current_cell->yup  = NULL;

        return cell_offset;
    }
}


tree_man
read_src ( tree_man* src )
{
    //----------Initialization------------
    int offset = SIGNATURE_SIZE;
    int status = Success;
    int desc = open( filename, O_RDONLY );

    check_tree( desc + 1, "Cannot find source file, check repo correctness " )
    //-----------Preparations-------------
    size_t byn_size = Getsize( desc );

    char* data = ( char* ) mmap( NULL, byn_size, PROT_READ, MAP_PRIVATE, desc, 0 );

    check_tree( ( data == MAP_FAILED ) ? false : true, "Failed to mmap src file in read_src " );

    int size = *( ( int* ) data );

    struct node* tree = ( node* ) calloc( size, sizeof( node ) );

    check_tree( tree, "Failed to allocate tree in read_src " );

    //------------Reading into tree------------------
    check_tree( ( status = read_elem( data, &offset, tree, 0 ) ) - Failure, "Reading failure " );

    close( desc );

    if ( src )
        *src = { .tree = tree, .byn = data, .byn_size = byn_size, .status = Success, .amount = size };
    return { .tree = tree, .byn = data, .byn_size = byn_size, .status = Success, .amount = size };
}
