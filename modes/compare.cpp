#include <assert.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

#include "../akin_config.h"
#include "../Stack/stack.h"
#include "speak.h"
#include "../debug/debug_utility.h"
#include "mode_utility.h"
#include "../Stack/utility/colours.h"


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
        {
            stack_push( stk, curr );
            return true;
        }
        else
            return false;
    }
    stack_push( stk, curr );
    if ( !strncmp( curr->sentence, leave, fmin( strlen( leave ), curr->sentence_size ) ) && curr->sentence_size == strlen( leave ) )
        return true;

    bool status = find_leave( curr->yup,  leave, stk );

    if ( !status )
        status = find_leave( curr->nope, leave, stk );

    if ( !status ) stack_pop( stk );

    return status;
}


static void
prep_cycle( stack* to_print, size_t num, char answ[ 5 ] )
{
    assert( to_print );

    print_my( to_print->data[ num ]->sentence, to_print->data[ num ]->sentence_size );

    if ( to_print->data[ num ]->yup == to_print->data[ num + 1 ] )
        memcpy( answ, "yup", 3 );
    else
        memcpy( answ, "nop", 3 );

}


static void
print_dependencies ( stack* high, stack* deep, const char* leave_high, const char* leave_deep )
{
    assert( high );
    assert( deep );

    char answ[ 5 ] = "yup";

    for ( int i = 1; i + 1 < deep->size; i++ )
    {
        prep_cycle( deep, i, answ );

        if ( i < high->size && deep->data[ i ]->sentence_size == high->data[ i ]->sentence_size &&
             !strncmp( deep->data[ i ]->sentence, high->data[ i ]->sentence, deep->data[ i ]->sentence_size ) )
            printf( GRN "--(%s)->" reset, answ );
        else
            printf( RED "--(%s)->" reset, answ );
    }
    printf( HCYN "%s\n\n" reset, leave_deep );

    for ( int i = 1 ; i + 1 < high->size; i++ )
    {
        prep_cycle( high, i, answ );

        if ( deep->data[ i ]->sentence_size == high->data[ i ]->sentence_size &&
             !strncmp( deep->data[ i ]->sentence, high->data[ i ]->sentence, deep->data[ i ]->sentence_size ) )
            printf( GRN "--(%s)->" reset, answ );
        else
            printf( RED "--(%s)->" reset, answ );
    }
    printf( HCYN "%s\n" reset, leave_high );
}


static int
handle_dependencies ( stack* high, stack* deep, const char* leave_high, const char* leave_deep )
{
    assert( high );
    assert( deep );

    print_dependencies( high, deep, leave_high, leave_deep );

    stack_destr( high );
    stack_destr( deep );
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
        handle_dependencies( &stk2, &stk1, leave2, leave1 );
    else
        handle_dependencies( &stk1, &stk2, leave1, leave2 );

    return CMP_SUCCESS;
}


void
handle_leaves_cmp ( tree_man* tree )
{
    assert( tree );

    char leave1 [ MAX_ANSW_SIZE ] = "";
    char leave2 [ MAX_ANSW_SIZE ] = "";
    char sentence [ MAX_ANSW_SIZE ] = "yup";

    while ( !strcmp( sentence, "yup" ) || !strcmp( sentence, "yes" ) )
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
