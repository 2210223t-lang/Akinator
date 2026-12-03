#include <assert.h>
#include <stdlib.h>

#include "../akin_config.h"
#include "raylib.h"

static bool need_q = false;


void
switch_quiz ( void )
{
    need_q = !need_q;
}

