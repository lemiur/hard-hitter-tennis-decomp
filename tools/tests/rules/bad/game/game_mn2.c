// game_mn2.c -- examples for tools/rules.c: planted violations

#include "common.h"

RwInt32 Effect_stepCol;    //! R2 match

/*
================
game_ChangeGmodeColorInit
================
*/
void game_ChangeGmodeColorInit(void)
{
    RwInt32 i;    //! R17 match

    Effect_stepCol = 0;
}
