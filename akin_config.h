#pragma once

#include <stdio.h>

#define SIGNATURE_SIZE 4
#define MAX_ANSW_SIZE 128
#define STACK_MIN_INIT 10
#define NO_VARIANT_MENT "Variant isn't filled."

enum
AKIN_ERROR
{
    Failure = -1,
    Success = 0,
};


struct
node
{
    size_t sentence_size;
    char*        sentence;
    node*             yup;
    node*            nope;
};


struct
tree_man
{
    node* tree;
    char*  byn;
    size_t byn_size;
    int status;
    int amount;
};
