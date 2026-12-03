#pragma once

#include "../akin_config.h"
#include <ApplicationServices/ApplicationServices.h>


int
speak ( const char* speech, int size );

int
say_node ( node* current );

OSErr
open_channel ( const char* name );

#define INTRO_AKIN "Hello, i'm glad to introduce you ASS. Akinator Super Software\n"
#define FUNC_AKIN "To proceed, you must choose one of next functions:\n"\
                  "1) Start akinator game\n"\
                  "2) Compare 2 leaves\n"\
                  "3) Add extra questions\n"\
                  "4) Check full database\n"
#define NO_VARIANT_AKIN "Cannot find correct answer, do you want to add new one?\n"
#define AKIN_END "Do you want to continue game?\n"
#define NO_VARIANT_CMP "Cannot find correct answer. Do you want to try again?\n"
#define CONTINUE_CMP "Do you want to try again?\n"
#define EXISTING_OPTION "Unfortunately such option already exist.\n"
#define NO_MENTIONED_OPTION "Can't find option specified.\n"
#define CHANGING_OPTION "What answer do you want to add it after?\n"
#define CHANGING_TYPE "Do you wanna mention it as a leave or as a node?\n"
#define CHG_TRY_AGAIN "Incorrect format, try again or enter e to exit.\n"
#define SEQUENCE_ASK "Previous node isn't final, do you want to place all next elems after yup option?\n"
#define REPEAT_CHN "End of changing mode, wanna try again?\n"
#define BYE_BYE_BAY "Thanks for using ASS, hope that you'll decide to use our tools again, goodbye.\n"
#define NEW_LOOP_TERM "Choose mode once more, or press e to escape.\n"
#define FAILURE_DETECTED "Detected failure, pushing you out of ASS.\n"
#define PLUG_TEXT "No appropriate answer\n"
#define ADD_AFTER_LEAVE "Can't proceed addition after leave\n"
