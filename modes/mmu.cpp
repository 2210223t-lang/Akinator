#include <assert.h>

#include "../akin_config.h"
#include "../debug/debug_utility.h"
#include "mmu.h"



int
init_mmu ( tree_man* data )
{
    assert( data );
    if ( data->tree_mmu.areas )
        return Failure;

    data->tree_mmu.capacity = 1;

    data->tree_mmu.areas = ( memory_area* ) calloc( MIN_MMU_AREA_COUNT, sizeof( memory_area ) );
    check( data->tree_mmu.areas, "Failure: can't allocate tree_mmu struct" );

    data->tree_mmu.areas[ 0 ].zone = ( char* ) calloc( MIN_MMU_AREA_SIZE * MAX_ANSW_SIZE, sizeof( char ) );
    check( data->tree_mmu.areas[ 0 ].zone, "Failure: can't allocate tree_mmu area" );

    data->tree_mmu.areas[ 0 ].array = ( node* ) calloc ( MIN_MMU_AREA_SIZE, sizeof( node ) );
    check( data->tree_mmu.areas[ 0 ].array, "Failure: can't allocate tree_mmu area " );

    data->tree_mmu.areas[ 0 ].size_zone = 0;
    data->tree_mmu.areas[ 0 ].size_arr = 0;
    return Success;
}


static int
add_area_mmu( tree_man* data )
{
    assert( data );

    data->tree_mmu.capacity++;

    memory_area* temp = ( memory_area* ) realloc( data->tree_mmu.areas, data->tree_mmu.capacity * sizeof( memory_area ) );
    check( temp, "Failed to reallocate mmu" );

    data->tree_mmu.areas = temp;

    char* temp_zone = ( char* ) calloc( MAX_ANSW_SIZE * MIN_MMU_AREA_SIZE, sizeof( char ) );
    check( temp_zone, "Failure: can't allocate new zone for mmu " );

    node* temp_arr = ( node* ) calloc( MIN_MMU_AREA_SIZE, sizeof( node ) );
    check( temp_arr, "Failure: can't allocate new array for mmu " );

    data->tree_mmu.areas[ data->tree_mmu.capacity - 1 ].zone = temp_zone;
    data->tree_mmu.areas[ data->tree_mmu.capacity - 1 ].array = temp_arr;
    data->tree_mmu.areas[ data->tree_mmu.capacity - 1 ].size_zone = 0;
    data->tree_mmu.areas[ data->tree_mmu.capacity - 1 ].size_arr = 0;

    return Success;
}


char*
locate_mmu_str ( tree_man* data, const char* sentence )
{
    assert( data );
    assert( sentence );

    data->tree_mmu.was_used = true;
    size_t num = data->tree_mmu.capacity - 1;

    if ( data->tree_mmu.areas[ num ].size_zone < MIN_MMU_AREA_SIZE )
    {
        memcpy( data->tree_mmu.areas[ num ].zone + data->tree_mmu.areas[ num ].size_zone * MAX_ANSW_SIZE,
                sentence, fmin( strlen( sentence ), MAX_ANSW_SIZE ) );
        return data->tree_mmu.areas[ num ].zone + MAX_ANSW_SIZE * data->tree_mmu.areas[ num ].size_zone++;
    }

    if ( Success == add_area_mmu( data ) )
        return locate_mmu_str( data, sentence );

    return 0;
}


node*
locate_mmu_node ( tree_man* data )
{
    assert( data );

    data->tree_mmu.was_used = true;
    size_t num = data->tree_mmu.capacity - 1;

    if ( data->tree_mmu.areas[ num ].size_arr < MIN_MMU_AREA_SIZE )
        return data->tree_mmu.areas[ num ].array + data->tree_mmu.areas[ num ].size_arr++;

    if ( add_area_mmu( data ) == Success )
        return locate_mmu_node( data );

    return 0;
}


void
destr_mmu ( tree_man* tree )
{
    assert( tree );

    if ( tree->tree_mmu.was_used )
    {
        for ( int i = 0; i < tree->tree_mmu.capacity; i++ )
        {
            free( tree->tree_mmu.areas[ i ].array );
            free( tree->tree_mmu.areas[ i ].zone );
        }
        free( tree->tree_mmu.areas );
    }
    tree->tree_mmu = { .was_used = false };
}
