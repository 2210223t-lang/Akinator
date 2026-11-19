#pragma once

#include "log.h"
#include "colours.h"


#define check( condition, sentence )\
        if ( !( condition ) )\
        {\
            printlg( RED sentence "%s:%d</p>\n\n", __FILE__, __LINE__ );\
            printf( sentence "\e[0;96m%s:%d\e[0m\n\n", __FILE__, __LINE__ );\
            return Failure;\
        }


#define check_tree( condition, sentence )\
        if ( !( condition ) )\
        {\
            printlg( RED sentence "%s:%d</p>\n\n", __FILE__, __LINE__ );\
            printf( sentence "\e[0;96m%s:%d\e[0m\n\n", __FILE__, __LINE__ );\
            return { .status = Failure };\
        }
