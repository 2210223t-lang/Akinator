#pragma once

#include <stdlib.h>

#include "../akin_config.h"


static const size_t MIN_MMU_AREA_SIZE = 20;
static const size_t MIN_MMU_AREA_COUNT = 1;


int
init_mmu ( tree_man* data );

char*
locate_mmu_str ( tree_man* data, const char* sentence );

node*
locate_mmu_node ( tree_man* data );

void
destr_mmu ( tree_man* tree );
