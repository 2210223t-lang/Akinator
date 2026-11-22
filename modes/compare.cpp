#include <assert.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

#include "../akin_config.h"
#include "../Stack/stack.h"
#include "speak.h"
#include "../debug/debug_utility.h"
#include "mode_utility.h"


enum
RETURN_VALUES_CMP
{
    FIRST_FORBIDEN = 1,
    SECOND_FORBIDEN = 2,
    CMP_SUCCESS = 0,
};



static size_t
print_my ( char* string, size_t n )
{
    assert( string );

    size_t count = 0;

    while ( count < n && *( string + count ) && *( string + count ) != '?' )
        putchar( *( string + count++ ) );

    putchar( '\n' );

    return count;
}


static bool
find_leave ( node* curr, const char* leave, stack* stk )
{
    assert( leave );
    assert( curr );

    if ( !curr->yup && !curr->nope )
    {
        if ( !strncmp( curr->sentence, leave, fmin( curr->sentence_size, strlen( leave ) ) ) && strlen( leave ) == curr->sentence_size )
            return true;
        else
            return false;
    }

    stack_push( stk, curr->sentence );

    bool status = find_leave( curr->yup,  leave, stk );

    if ( !status )
        status = find_leave( curr->nope, leave, stk );


    if ( !status )
        status = stack_pop( stk );

    return status;

}


uint64_t
organise_dependencies ( stack* high, stack* deep, char** diff, char** simi, size_t* diff_count, size_t* simi_count )
{
    assert( high );
    assert( deep );
    assert( simi );
    assert( diff );

    char* deep_buff = 0;
    char* high_buff = 0;

    for ( int i = 0; i < deep->size; i++ )
    {
        if ( deep->size - i > high->size )
            diff[ ( *diff_count )++ ] = stack_pop( high );
        else
        {
            deep_buff = stack_pop( deep );
            high_buff = stack_pop( high );

            if ( !strncmp( deep_buff, high_buff, fmin( my_strlen( deep_buff ), my_strlen( high_buff ) ) ) )
                simi[ ( *simi_count )++ ] = deep_buff;
            else
            {
                diff[ *diff_count ] = deep_buff;
                diff[ deep->size + ( *diff_count )++ ] = high_buff;
            }
        }
    }

    return ( *simi_count ) * pow( 2, 32 ) + *diff_count;//< I'm returning
}


static void
sayNspeak_dependencies ( char** diff, char** simi, size_t diff_count, size_t simi_count, bool need_speak )
{
    assert( diff );
    assert( simi );

    speak( "Differences:", 12 );
    for ( int i = 0; i < diff_count; i++ )
        if ( need_speak )
            speak( *( diff + i ), my_strlen( *( diff + i ) ) );
        else
            print_my( *( diff + i ), my_strlen( *( diff + i ) ) );

    speak( "Similarities:", 13 );
    for ( int j = 0; j < simi_count; j++ )
        if ( need_speak )
            speak( *( simi + j ), my_strlen( *( simi + j ) ) );
        else
            print_my( *( simi + j ), my_strlen( *( simi + j ) ) );
}


static int
handle_dependencies ( stack* high, stack* deep )
{
    assert( high );
    assert( deep );

    char buff[ MAX_ANSW_SIZE ] = "";
    bool need_to_speak = false;

    char** diff = ( char** ) calloc( 2 * deep->size, sizeof( char* ) );
    check( diff, "Memory allocation failure" );
    size_t diff_count = 0;

    char** simi = ( char** ) calloc(  high->size, sizeof( char* ) );
    check( simi, "Memory allocation failure" );
    size_t simi_count = 0;

    organise_dependencies( high, deep, diff, simi, &diff_count, &simi_count );

    snprintf( buff, MAX_ANSW_SIZE, "Program detected %zd similarities and %zd differences, do you want to hear them?"
                                   " Otherwise they will be printed in terminal", simi_count, diff_count );

    speak( buff, strlen( buff ) );

    scanf( "%127s", buff );

    if ( !strcmp( buff, "yup" ) || !strcmp( buff, "yes" ) )
        need_to_speak = true;

    sayNspeak_dependencies( diff, simi, diff_count, simi_count, need_to_speak );


    free( diff );
    free( simi );
    return CMP_SUCCESS;
}


static int
leaves_cmp ( tree_man* tree, const char* leave1, const char* leave2 )
{
    assert( tree );
    assert( leave1 );
    assert( leave2 );

    stack stk1 = {};
    stack stk2 = {};

    stack_init( &stk1, STACK_MIN_INIT );
    stack_init( &stk2, STACK_MIN_INIT );

    if ( !find_leave( tree->tree, leave1, &stk1 ) )
        return FIRST_FORBIDEN;
    if ( !find_leave( tree->tree, leave2, &stk2 ) )
        return SECOND_FORBIDEN;


    if ( stk1.size > stk2.size )
        handle_dependencies( &stk2, &stk1 );
    else
        handle_dependencies( &stk1, &stk2 );

    return CMP_SUCCESS;
}


void
handle_leaves_cmp ( tree_man* tree )
{
    assert( tree );

    char leave1 [ MAX_ANSW_SIZE ] = "";
    char leave2 [ MAX_ANSW_SIZE ] = "";
    char sentence [ MAX_ANSW_SIZE ] = "yup";

    while ( !strcmp( sentence, "yup" ) || !strcmp( sentence, "nope" ) )
    {
        printf( "Type 1st leave: " );
        scanf( "%127s", leave1 );
        printf( "Type 2nd leave: " );
        scanf( "%127s", leave2 );

        switch( leaves_cmp( tree, leave1, leave2 ) )
        {
            case SECOND_FORBIDEN:
                snprintf( sentence, MAX_ANSW_SIZE, "Cannot find %s answer", leave2 );
                speak( sentence, strlen( sentence ) );
                break;

            case FIRST_FORBIDEN:
                snprintf( sentence, MAX_ANSW_SIZE, "Cannot find %s answer", leave1 );
                speak( sentence, strlen( sentence ) );
                break;

            default:
                printlg( "Comparing mode success.\n\n" );
                break;
        }

        speak( CONTINUE_CMP, strlen( CONTINUE_CMP ) );

        scanf( "%127s", sentence );
    }

}
