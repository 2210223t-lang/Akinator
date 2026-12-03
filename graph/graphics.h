#pragma once

#include <stdlib.h>


enum QUIZ_ANSWER
{
    QUIZ_CLOSED = -1,
    QUIZ_NOPE   = 0,
    QUIZ_YUP    = 1,
};

void
switch_quiz ( void );

bool
quiz_enabled ( void );

int
print_quiz ( const char* question, size_t size );
