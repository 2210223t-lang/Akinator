#include <assert.h>
#include <cstdio>
#include <math.h>
#include <string.h>

#include "../akin_config.h"
#include "mode_utility.h"
#include "../debug/debug_utility.h"
#include "speak.h"
#include "mmu.h"
#include "../debug/debug_utility.h"

//--------------Plug-related functions--------------
char plug_txt[ MAX_ANSW_SIZE ] = PLUG_TEXT;
node* plug = 0;

static int
implicit_plug ( tree_man* tree )
{
    plug = locate_mmu_node( tree );
    plug->sentence = locate_mmu_str( tree, plug_txt );
    plug->sentence_size = strlen( plug_txt );
    check( plug && plug->sentence, "Error: implicit of plug.\n" );
    return Success;
}
//-------------------------------------------------

static node*
find_leave ( node* curr, char* example, size_t ex_size )
{
    assert( curr );
    assert( example );

    node* temp = {};

    if ( !strncmp( example, curr->sentence, fmin( ex_size, curr->sentence_size ) ) && ex_size == curr->sentence_size )
        return curr;

    if ( curr->yup && ( temp = find_leave( curr->yup, example, ex_size ) ) )
        return temp;

    if ( curr->nope && ( temp = find_leave( curr->nope, example, ex_size ) ) )
        return temp;

    return 0;
}


static int
choose_sequence ( node* backup, node* new_elem )
{
    assert( backup );
    assert( new_elem );

    char sent[ MAX_ANSW_SIZE ] = "";

    speak( SEQUENCE_ASK, strlen( SEQUENCE_ASK ) );
    check( 1 + scanf( "%127s", sent ), "Failure: can't read from stdin" );

    if ( !strcmp( sent, "yup" ) || !strcmp( sent, "yes" ) )
        new_elem->yup = backup;
    else
        new_elem->nope = backup;

    return Success;
}


static int
fill_node ( node* prev, node* new_elem, bool is_yup, bool is_leave )
{
    assert( prev );
    assert( new_elem );

    node* backup = nullptr;

    if ( is_leave )
    {
        if ( is_yup )
            prev->yup = new_elem;
        else
            prev->nope = new_elem;

        new_elem->yup = 0;
        new_elem->nope = 0;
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
        new_elem->yup = plug;
        new_elem->nope = plug;
        check( choose_sequence( backup, new_elem ) -  Failure, "" );
    }
    return Success;
}


static int
fill_type ( char* sent, bool* is_leave )
{
    assert( sent );
    assert( is_leave );

    bool keep_going = true;
    speak( CHANGING_TYPE, strlen( CHANGING_TYPE ) );

    while ( keep_going )
    {
        check( 1 + scanf( "%127s", sent ), "Failure: can't read from stdin" );
        if ( !strcmp( sent, "leave" ) )
        {
            *is_leave = true;
            keep_going = false;
        }
        else if ( !strcmp( sent, "node" ) )
        {
            *is_leave = false;
            keep_going = false;
        }
        else if ( !strcmp( sent, "e" ) )
            return Success;
        else
            speak( CHG_TRY_AGAIN, strlen( CHG_TRY_AGAIN ) );
    }
    return Success;
}


static int
fill_option ( char* sent, bool* is_yup )
{
    assert( sent );
    assert( is_yup );
    printf( "eerror\n\n" );

    bool keep_going = true;


    speak( CHANGING_OPTION, strlen( CHANGING_OPTION ) );
    while ( keep_going )
    {
        check( 1 + scanf( "%127s", sent ), "Failure: can't read from stdin" );

        if ( !strcmp( "yup", sent ) || !strcmp( "yes", sent ) )
        {
            keep_going = false;
            *is_yup = true;
        }
        else if ( !strcmp( "nope", sent ) || !strcmp( "no", sent ) )
        {
            keep_going = false;
            *is_yup = false;
        }
        else
            printf( "Incorrect option, try again: " );
    }

    return Success;
}


static int
integrate_node ( node* prev, node* new_elem, tree_man* data )
{
    assert( prev );
    assert( new_elem );
    assert( data );

    bool keep_going = true;
    char sent[ MAX_ANSW_SIZE ] = "";
    bool is_leave = true;
    bool is_yup = false;

    check( fill_type( sent, &is_leave ) - Failure, "Error in integrating node.\n" );
    check( fill_option( sent, &is_yup ) - Failure, "Error in integrating node.\n" );
    check( fill_node( prev, new_elem, is_yup, is_leave ) - Failure, "Failure: can't fill new node" );

    if ( !is_leave )
        data->amount += 2;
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
    node* new_elem = locate_mmu_node( tree );
    bool is_leave = true;

    check( !find_leave( tree->tree, to_add, strlen( to_add ) ), EXISTING_OPTION );

    new_elem->sentence = to_add;
    new_elem->sentence_size = strlen( to_add );

    node* temp = find_leave( tree->tree, add_aft, strlen( add_aft ) );
    check( temp, NO_MENTIONED_OPTION );
    check( temp->yup && temp->nope, ADD_AFTER_LEAVE );

    return integrate_node( temp, new_elem, tree );
}


int
handle_changes ( tree_man* tree )
{
    assert( tree );
    //------------Initialization----------
    char sent[ MAX_ANSW_SIZE ] = "yup";
    char tmp_to_add[ MAX_ANSW_SIZE ] = "";
    int ext_stat = ( tree->tree_mmu.areas )? true : init_mmu( tree );
    check( ext_stat - Failure, FAILURE_DETECTED );

    implicit_plug( tree );

    while ( !strncmp( sent, "yup", 3 ) || !strncmp( "yes", sent, 3 ) )
    {
        //-------------What to add------------
        printf( "Enter sentence to add: " );
        skip_line();
        check( fgets( tmp_to_add, MAX_ANSW_SIZE, stdin ), "Failed to get value from the stdin " );
        tmp_to_add[ strcspn( tmp_to_add, "\n" ) ] = '\0';

        char* to_add = locate_mmu_str( tree, tmp_to_add );
        check( to_add, "Failure: can't locate sentence in memory " );

        //-------------What to add after----------
        char add_aft[ MAX_ANSW_SIZE ] = "";
        printf( "Enter sentence which after to add: " );
        check( fgets( add_aft, MAX_ANSW_SIZE, stdin ), "Failed to get value from the stdin " );
        add_aft[ strcspn( add_aft, "\n" ) ] = '\0';

        check( Failure - proceed_addition( to_add, add_aft, tree ), "Failure detected" );
        //-------------Loop condition------------
        speak( REPEAT_CHN, strlen( REPEAT_CHN ) );
        printf( "Enter decision: " );
        check( 1 + scanf( "%127s", sent ), "Failure: can't read from stdin" );
    }

    return ext_stat;
}
