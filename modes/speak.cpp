#include <ApplicationServices/ApplicationServices.h>
#include <unistd.h>
#include <ApplicationServices/ApplicationServices.h>
#include <string.h>

#include "../akin_config.h"
#include "../debug/colours.h"


static SpeechChannel chan = 0;



void
my_print( const char* str, size_t size )
{
    assert( str );

    for ( int i = 0; i < size; i++ )
        putchar( *( str++ ) );
}


OSErr
open_channel ( const char* name )
{
    assert( name );

    SInt16 count = 0;
    OSErr err = CountVoices( &count );
    if ( err != noErr )
        return err;

    for ( int i = 1; i <= count; i++ ) {
        VoiceSpec voice;
        VoiceDescription desc;

        if ( GetIndVoice( i, &voice ) != noErr ||
            GetVoiceDescription( &voice, &desc, sizeof desc ) != noErr )
            continue;

        // Первый байт desc.name хранит длину имени.
        if ( desc.name[ 0 ] == strlen( name ) &&
            memcmp( desc.name + 1, name, strlen( name ) ) == 0)
            return NewSpeechChannel( &voice, &chan );
    }

    chan = 0;
    return voiceNotFound;
}


int
say_node ( node* current )
{
    assert( current );

    if ( chan == 0 )
    {
        printf( HCYN );
        my_print( current->sentence, current->sentence_size );
        printf( reset "\nEnter answer: " );
        return Success;
    }

    CFStringRef text = CFStringCreateWithBytes( kCFAllocatorDefault, ( const UInt8* ) current->sentence,
                                                current->sentence_size, kCFStringEncodingUTF8, false );

    if ( text != NULL )
    {
        if ( SpeakCFString( chan, text, NULL ) == noErr )
        {
            while ( SpeechBusy() )
                usleep( 100000 );
        }
        CFRelease( text );
    }

    return 0;
}


int
speak ( const char* speech, int size )
{
    if ( chan == 0 )
    {
        my_print( speech, size );
        return Success;
    }


    CFStringRef text = CFStringCreateWithBytes( kCFAllocatorDefault, ( const UInt8* ) speech,
                                                size, kCFStringEncodingUTF8, false );

    if ( text != NULL )
    {
        if ( SpeakCFString( chan, text, NULL ) == noErr )
        {
            while ( SpeechBusy() )
                usleep( 100000 );
        }
        CFRelease( text );
    }

    return 0;
}
