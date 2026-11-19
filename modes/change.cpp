#include <assert.h>
#include <math.h>
#include <string.h>

#include "../akin_config.h"
// #include "mode_utility.h"
// #include "../debug/debug_utility.h"
#include "speak.h"


char plug_txt[ MAX_ANSW_SIZE ] = NO_VARIANT_MENT;
node plug = { .sentence_size = strlen( NO_VARIANT_MENT ), .sentence = plug_txt };



static node*
find_leave ( node* curr, char* example, size_t ex_size )
{
    assert( curr );
    assert( example );

    node* temp = 0;

    if ( !strncmp( example, curr->sentence, fmin( ex_size, curr->sentence_size ) ) && curr->yup && curr->nope )
        return curr;

    temp = find_leave( curr->yup, example, ex_size );

    if ( !temp )
        temp = find_leave( curr->nope, example, ex_size );

    return temp;
}


static void
choose_sequence ( node* backup, node* new_elem )
{
    assert( backup );
    assert( new_elem );

    char sent[ MAX_ANSW_SIZE ] = "";

    speak( SEQUENCE_ASK, strlen( SEQUENCE_ASK ) );
    scanf( "%s", sent );

    if ( !strcmp( sent, "yup" ) || !strcmp( sent, "yes" ) )
        new_elem->yup = backup;
    else
        new_elem->nope = backup;
}


static void
fill_node ( node* prev, node* new_elem, bool is_yup, bool is_leave )
{
    assert( prev );
    assert( new_elem );

    node* backup = 0;

    if ( is_leave )
    {
        if ( is_yup )
            prev->yup = new_elem;
        else
            prev->nope = new_elem;

        *new_elem = { .sentence_size = strlen( plug_txt ), .sentence = plug_txt };
    }
    else
    {
        if ( is_yup )
        {
            backup = prev->yup;
            prev->yup = new_elem;
        }
        else
        {
            backup = prev->nope;
            prev->nope = new_elem;
        }

        new_elem->yup = &plug;
        new_elem->nope = &plug;

        if ( strncmp( backup->sentence, plug_txt, fmin( backup->sentence_size, strlen( plug_txt ) ) ) )
            choose_sequence( backup, new_elem );
    }

}


static int//FIXME add normal mmu
integrate_node ( node* prev, node* new_elem )
{
    assert( prev );
    assert( new_elem );

    bool keep_going = true;
    char sent[ MAX_ANSW_SIZE ] = "";
    bool is_leave = true;
    bool is_yup = false;

    speak( CHANGING_OPTION, strlen( CHANGING_OPTION ) );
    scanf( "%s", sent );

    while ( keep_going )
    {
        if ( !strcmp( sent, "leave" ) )
        {
            is_leave = true;
            keep_going = false;
        }
        else if ( !strcmp( sent, "node" ) )
        {
            is_leave = false;
            keep_going = false;
        }
        else if ( !strcmp( sent, "e" ) )
        {
            return Success;
        }
        else
            speak( CHG_TRY_AGAIN, strlen( CHG_TRY_AGAIN ) );
    }

    speak( CHANGING_OPTION, strlen( CHANGING_OPTION ) );
    scanf( "%s", sent );

    fill_node( prev, new_elem, is_yup, is_leave );

    return Success;
}


static int
proceed_addition ( char* to_add, char* add_aft, tree_man* tree )
{
    assert( to_add );
    assert( add_aft );
    assert( tree );

    char sent[ MAX_ANSW_SIZE ] = "";
    bool keep_going = true;
    node new_elem = {};//FIXME add normal mmu
    bool is_leave = true;


    if ( !find_leave( tree->tree, to_add, strlen( to_add ) ) )
    {
        speak( EXISTING_OPTION, strlen( EXISTING_OPTION ) );
        return Failure;
    }

    node* temp = find_leave( tree->tree, add_aft, strlen( add_aft ) );
    if ( !temp )
    {
        speak( NO_MENTIONED_OPION, strlen( NO_MENTIONED_OPION ) );
        return Failure;
    }

    return integrate_node( temp, &new_elem );
}


int
handle_changes ( tree_man* tree )
{
    assert( tree );

    char sent[ MAX_ANSW_SIZE ] = "yup";
    int ext_stat = 0;

    char tmp_to_add[ MAX_ANSW_SIZE ] = "";
    printf( "Enter sentence to add: " );
    scanf( "%s", tmp_to_add );
    char* to_add = strdup( tmp_to_add );

    char add_aft[ MAX_ANSW_SIZE ] = "";
    printf( "Enter sentence which after to add" );
    scanf( "%s", add_aft );

    while ( !strcmp( sent, "yup" ) || !strcmp( "yes", sent ) )
    {
        ext_stat = proceed_addition( to_add, add_aft, tree );

        speak( REPEATE_CHN, strlen( REPEATE_CHN ) );
        scanf( "%s", sent );
    }
    return ext_stat;
}
