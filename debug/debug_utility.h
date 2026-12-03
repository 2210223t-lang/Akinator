#pragma once

#include "log.h"
#include "colours.h"
#include "../modes/speak.h"


#define check( condition, sentence )\
        if ( !( condition ) )\
        {\
            speak( sentence, strlen( sentence ) );\
            printlg( RED sentence " %s:%d</p>\n\n", __FILE__, __LINE__ );\
            printf( sentence " \e[0;96m%s:%d\e[0m\n\n", __FILE__, __LINE__ );\
            return Failure;\
        }


#define check_tree( condition, sentence )\
        if ( !( condition ) )\
        {\
            speak( sentence, strlen( sentence ) );\
            printlg( RED sentence " %s:%d</p>\n\n", __FILE__, __LINE__ );\
            printf( sentence " \e[0;96m%s:%d\e[0m\n\n", __FILE__, __LINE__ );\
            return { .status = Failure };\
        }


#define $db fprintf( stderr, HCYN "RTRTRTRT\n" reset );
#define $s( sentence ) fprintf( stderr, HCYN "%s\n" reset, sentence );
#define $RT fprintf( stderr, "RTRTRTRT" );
