// game_cm2.c -- examples for tools/rules.c: a member the original's code really sets to itself

#include "common.h"

/*
================
game_CalgReplay8
================
*/
void game_CalgReplay8(Calg *calg)    //! R7
{
    calg->mode++;
    calg->mode = calg->mode;    //! R17
}
