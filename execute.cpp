#include <stdio.h>
#include <fcntl.h>

#include "modes/speak.h"
#include "modes/terminal.h"

int
main ( int argc, char** argv )
{

//     char asd[ 100 ] = "Hello, this is my new account, please, support a new youtuber";
//     OSErr err = open_channel("Good News");//Jamie (Premium)
//     if (err != noErr) {
//     fprintf(stderr, "open_channel failed: %d\n", (int)err);
//     return 1;
//     }
//
//     speak(asd, strlen(asd));

    run_prog( argc, argv );

    return 0;
}
