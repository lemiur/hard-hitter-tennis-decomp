// ai_bs.c -- examples for tools/rules.c: statics inside functions that share a name are the original's own

#include "common.h"

/*
================
ai_AlgBsCrossRally
================
*/
int ai_AlgBsCrossRally(AI *ai)
{
    static int score_charatype[16] = {15, 10, 15, 10, 10, 15, 15, 10};
    static int score_bonus[9] = {5, 0, -5};
    int s;
    int sgn;

    s = score_charatype[ai->level] + score_bonus[0];
    sgn = s < 0 ? -1 : 1;
    return s * sgn;
}

/*
================
ai_AlgBsCrossHardHit
================
*/
int ai_AlgBsCrossHardHit(AI *ai)
{
    static int score_charatype[16] = {10, 10, 15};
    static int score_bonus[9];
    int s, sgn;    // sgn is unused: the debug info lists it

    s = score_charatype[ai->level];
    return s;
}
