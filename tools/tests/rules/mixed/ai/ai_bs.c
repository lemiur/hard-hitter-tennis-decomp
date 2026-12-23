// ai_bs.c -- examples for tools/rules.c: statics in the wrong scope, functions in the wrong order

#include "common.h"

static int score_bonus[9];    //! R7

/*
================
ai_AlgBsCrossHardHit
================
*/
int ai_AlgBsCrossHardHit(AI *ai)
{
    static int nation_name[4];    //! R7
    int s;
    int sgn;

    s = score_bonus[0] + nation_name[1];
    s = ((int *) ai)[6];    //! R4
    s = *((int *) ai + 6);    //! R4
    s = ((int *) ai)[0] + ((int *) score_bonus)[3] + ((int *) ai)[s];
    sgn = 1;
    return s * sgn;
}

/*
================
ai_AlgBsCrossRally
================
*/
int ai_AlgBsCrossRally(AI *ai)    //! R15, R7
{
    int s;    // sgn is missing

    s = 1;
    return s;
}

/*
================
ai_BsRecordScoreDisp

The original does have a test of this member, but an if with one test and no else leaves no instructions
================
*/
static void ai_BsRecordScoreDisp(AI *ai)
{
    PLYR_SHOT_RECORD *rec_test;

    rec_test = ai->plyr->record[0];
    if (rec_test->situation & 0x40) {    //! R17 match
        // nothing under this test in the release
    }
    if (rec_test->situation & 0x10) {    //! R17 match
    }
}
