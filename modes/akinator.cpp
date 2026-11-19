#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/param.h>

#include "../akin_config.h"
#include "speak.h"



void
print_my ( const char* sent, size_t size )
{
    assert( sent );

    for ( int i = 0; i < size; i++ )
        putchar( *( sent + i ) );
}


void
guess ( tree_man* tree )
{
    assert( tree );

    struct node* curr = tree->tree;
    char answ[ MAX_ANSW_SIZE ] = "";

    while ( curr->nope || curr->yup )
    {
        speak( curr->sentence, curr->sentence_size );

        scanf( "%s", answ );

        if ( !strcmp( answ, "yup" ) || !strcmp( answ, "yes" ) )
            curr = curr->yup;

        else if ( !strcmp( answ, "nope" ) || !strcmp( answ, "no" ) )
            curr = curr->nope;
    }

    if ( !strcmp( curr->sentence, "No variants" ) )
    {
        speak( NO_VARIANT_AKIN, strlen( NO_VARIANT_AKIN ) );
        scanf( "%s", answ );

        if ( !strcmp( answ, "yup" ) || !strcmp( answ, "yes" ) )
        {
            printf( "Enter new answer: " );
            scanf( "%s", answ );
            curr->sentence = answ;
            curr->sentence_size = strlen( answ );

            return ;
        }
    }
    speak( curr->sentence, curr->sentence_size );
    //TODO add asking about satisfied r not user with answer
}


void
akinator ( tree_man* tree )
{
    assert( tree );

    char answ[ MAX_ANSW_SIZE ] = "yes";

    while ( !strcmp( answ, "yup" ) || !strcmp( answ, "yes" ) )
    {
        guess( tree );

        speak( AKIN_END, strlen( AKIN_END ) );

        scanf( "%s", answ );
    }

}
