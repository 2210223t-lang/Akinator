#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <getopt.h>
#include <unistd.h>

#include "../akin_config.h"
#include "../debug/debug_utility.h"
#include "../convert/read.h"
#include "../convert/write.h"
#include "terminal.h"
#include "speak.h"
#include "akinator.h"
#include "compare.h"
#include "change.h"
#include "../debug/dump.h"
#include "../graph/graphics.h"
#include "../debug/debug_utility.h"



static void
Terminal ( int argc, char** argv )
{
    int ch = 0;

    while ( ( ch = getopt( argc, argv, "v:q" ) ) != -1 )
    {
        switch ( ch )
        {
            case 'v':
                if ( open_channel( optarg ) == voiceNotFound )
                    printf( "Cannot find voice specified.\n" );
                break;
            case 'q':
                switch_quiz();
                break;

            default:
                printlg( "Error: Getopt failure.\n\n" );
                return;
        }
    }
}


static void
exit_prog ( tree_man* data )
{
    assert( data );

    write_save( data );

    if ( data->tree )
        free( data->tree );

    if ( data->tree_mmu.areas )
    {
        for ( int i = 0; i < data->tree_mmu.capacity; i++ )
        {
            free( data->tree_mmu.areas[ i ].zone );
            free( data->tree_mmu.areas[ i ].array );
        }
        free( data->tree_mmu.areas );
    }
}


int
run_prog ( int argc, char** argv )
{
    //-----------------Setup + intro------------------
    logger_open();
    Terminal( argc, argv );

    speak( INTRO_AKIN, strlen( INTRO_AKIN ) );
    speak(  FUNC_AKIN, strlen(  FUNC_AKIN ) );

    //------------Reading from data-base--------------
    tree_man data = read_src( 0 );

    char d = 0;
    while ( scanf( "    %c", &d ) == 1 && ( d == '1' || d == '2' || d == '3' || d == '4' ) )
    {
        check( data.status - Failure, "Failed to read from src-file. Data-base corruption " );

        switch ( d )
        {
            case '1':
                check( akinator( &data ) - Failure, "Can't proceed working" );
                if ( data.tree_mmu.was_used )
                {
                    exit_prog( &data );
                    read_src( &data );
                }
                break;

            case '2':
                handle_leaves_cmp( &data );
                break;

            case '3':
                check( handle_changes( &data ) - Failure, "Can't proceed working" );
                exit_prog( &data );
                read_src( &data );
                check( data.status - Failure, "Failed to reread from src-file. Data-base corruption " );
                break;

            case '4':
                dump_graph( &data );
                break;

            default:
                return Failure;
                break;
        }
        speak( NEW_LOOP_TERM, strlen( NEW_LOOP_TERM ) );
    }
    exit_prog( &data );
    speak( BYE_BYE_BAY, strlen( BYE_BYE_BAY ) );
    logger_close();
    return Success;
}
