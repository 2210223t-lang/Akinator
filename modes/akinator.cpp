#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/param.h>

#include "../akin_config.h"
#include "speak.h"
#include "../debug/debug_utility.h"
#include "mmu.h"
#include "../graph/graphics.h"



void
print_my ( const char* sent, size_t size )
{
    assert( sent );

    for ( int i = 0; i < size; i++ )
        putchar( *( sent + i ) );
}


static int
no_answer ( tree_man* tree, node* curr, char* sent )
{
    assert( tree );
    assert( curr );
    assert( sent );

    if ( !strncmp( curr->sentence, PLUG_TEXT, fmin( strlen( PLUG_TEXT ), curr->sentence_size ) ) &&
          strlen( PLUG_TEXT ) == curr->sentence_size )
    {
        speak( NO_VARIANT_AKIN, strlen( NO_VARIANT_AKIN ) );
        check( 1 + scanf( "%127s", sent ), "Failure: can't read from stdin" );

        if ( !strcmp( sent, "yup" ) || !strcmp( sent, "yes" ) )
        {
            printf( "Enter new answer: " );
            check( 1 + scanf( "%127s", sent ), "Failure: can't read from stdin" );

            curr->sentence = locate_mmu_str( tree, sent );
            curr->sentence_size = strlen( sent );

            return Success;
        }
    }

    return Success;
}


static int
quiz_proceed ( node* curr, char* sent )
{
    int out = print_quiz( curr->sentence, curr->sentence_size );

    if ( out == QUIZ_YUP )
        strcpy( sent, "yup" );
    else if ( out == QUIZ_NOPE )
        strcpy( sent, "nope" );
    else
    return Failure;

    return Success;
}


static int
guess ( tree_man* tree )
{
    assert( tree );

    struct node* curr = tree->tree;
    char sent[ MAX_ANSW_SIZE ] = "";

    while ( curr->nope || curr->yup )
    {
        say_node( curr );
        printf( "Enter answer: " );
        if ( quiz_enabled() )
            quiz_proceed( curr, sent );
        else
            check( 1 + scanf( "%127s", sent ), "Failure: can't read from stdin" );

        if ( !strcmp( sent, "yup" ) || !strcmp( sent, "yes" ) )
            curr = curr->yup;
        else if ( !strcmp( sent, "nope" ) || !strcmp( sent, "no" ) )
            curr = curr->nope;
    }

    no_answer( tree, curr, sent );
    say_node( curr );
    printf( reset );
    //TODO mb add asking about satisfied r not user with answer
    return Success;
}


int
akinator ( tree_man* tree )
{
    assert( tree );
    if ( !tree->tree_mmu.areas )
        init_mmu( tree );

    char sent[ MAX_ANSW_SIZE ] = "yes";

    while ( !strcmp( sent, "yup" ) || !strcmp( sent, "yes" ) )
    {
        check( Failure - guess( tree ), "Failure: guessing mode incorrect exit, can't proceed working" );

        speak( AKIN_END, strlen( AKIN_END ) );

        check( 1 + scanf( "%127s", sent ), "Failure: can't read from stdin" );
    }

    return Success;
}
