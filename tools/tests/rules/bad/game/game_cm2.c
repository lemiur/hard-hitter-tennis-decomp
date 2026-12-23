// game_cm2.c -- examples for tools/rules.c: the original's code speaks for one operand, once

#include "common.h"

/*
================
game_CalgReplay8

Its code sets mode to itself once, and nothing else
================
*/
void game_CalgReplay8(Calg *calg)    //! R7
{
    RwInt32 t;

    t = calg->alg_no;
    calg->alg_no = calg->alg_no;    //! R17 match
    t = t;    //! R17 match
    calg->mode = calg->mode;    //! R17
    calg->mode = calg->mode;    //! R17 match
    if ((calg->mode = calg->mode) == t) {    //! R17 match
        calg->mode = 0;
    }
}
