#include <assert.h>
#include <stdio.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "log.h"
#include "../akin_config.h"


static char filename[ PATH_MAX ] = "debug/pic.dot";



void
convert_svg ( void )
{
    system( "dot -Tsvg debug/pic.dot -o debug/pic.svg" );
}


static void
print_label ( FILE* out, const node* current )
{
    fputc( '"', out );

    for ( size_t i = 0; i < current->sentence_size; i++ )
    {
        unsigned char ch = current->sentence[ i ];

        switch ( ch )
        {
            case '"':  fputs( "\\\"", out ); break;
            case '\\': fputs( "\\\\", out ); break;
            case '\n': fputs( "\\n",  out ); break;
            case '\r': fputs( "\\r",  out ); break;
            case '\t': fputs( "\\t",  out ); break;
            default:   fputc( ch, out );     break;
        }
    }

    fputs( "\"]\n", out );
}


static void
dump_node ( node* curr, FILE* file, size_t* id )
{
    assert( curr );
    assert( file );

    size_t curr_id = ( *id )++;
    bool leaf = !curr->yup && !curr->nope;

    fprintf( file, "  n%zd [shape=%s, color = \"%s\", style = filled, label=", curr_id, leaf ? "box" : "ellipse", leaf ? "#86d14d" : "#6fa0d5" );
    print_label( file, curr );

    if ( curr->yup )
    {
        fprintf( file, "  n%zu -> n%zu [ color = \"#05ee5a\", label=\"%s\"];\n",
                    curr_id, *id, "yup" );
        dump_node( curr->yup, file, id );
    }
    if ( curr->nope )
    {
        fprintf( file, "  n%zu -> n%zu [ color = \"#ee0595\", label=\"%s\"];\n",
                    curr_id, *id, "nope" );
        dump_node( curr->nope, file, id );
    }
}


int
dump_graph ( tree_man* data )
{
    assert( data );

    FILE* file = fopen( filename, "w" );
    if ( !file )
        return Failure;

    fprintf( file, "digraph {\n  graph [ rankdir=TB ];\n" );

    size_t id = 0;
    dump_node( data->tree, file, &id );
    fputs( "}\n", file );

    fclose( file );
    convert_svg();
    system( "open debug/pic.svg" );
    return Success;
}
