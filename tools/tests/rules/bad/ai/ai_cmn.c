// ai_cmn.c -- examples for tools/rules.c: planted violations. Each marked line must be reported, and nothing else.

#include "common.h"
#include "ai/ai_move.s"    //! R18 match

#define POWER_AT 0x58
#define AT(type, p, n) (*(type *) ((char *) (p) + (n)))
#define NOTHING 0

typedef struct {    //! R1 match
    PLYR *plyr;
    AI *other_ai[4];
} AIHead;    //! R1

struct Work {    //! R1 match, R1
    int count;
};

typedef struct {
    float x;
    float y;
    float z;
} MagVec;    //! R1 match

extern int Effect_Init;    //! R2 match

volatile int ai_flag;    //! R17 match, R7

/*
================
ai_SetHitTime

Offset casts
================
*/
int ai_SetHitTime(AI *ai)
{
    int cnt;
    float z;

    cnt = ((AIHead *) ai)->other_ai[0] != NULL;
    cnt = *(int *) ((char *) ai + 0x18);    //! R4 match
    z = *(float *) ((char *) ai + POWER_AT);    //! R4 match
    AT(int, ai, 24) = cnt;    //! R4 match
    *(int *) ((u_char *) ai + 0x18) |= 1;    //! R4 match
    *((int *) ((char *) ai + 4 * 6)) = 0;    //! R4 match
    ((PLYR *) ((RwUInt8 *) ai->plyr + 16))->is_server = 0;    //! R4 match
    ((int *) (((char *) ai) + 8))[0] = 1;    //! R4 match
    cnt = *(int *) ((int) ai + 0x18);    //! R4 match
    cnt = *(int *) (0x18 + (unsigned int) ai);    //! R4 match
    cnt = *(int *) &((char *) ai)[24];    //! R4 match
    cnt = ((char *) ai)[24];    //! R4 match
    cnt = *((char *) ai + 24);    //! R4 match
    cnt = (int) *(short *) ((char *) ai->plyr->ball + 2);    //! R4 match
    ai->power = z * *(float *) ((char *) &ai->plyr->ball->shot_type + 4);    //! R4 match
}

/*
================
ai_GetHitDistX

Dummies, volatile and steering statements
================
*/
float ai_GetHitDistX(AI *ai)
{
    volatile int cnt;    //! R17 match
    float z;    //! R17 match
    int dummy;    //! R17 match
    int spill;    //! R17 match
    int carried = 0;    //! R17 match
    volatile int *alias = &cnt;    //! R17 match, R7
    int *volatile fixed;    //! R17 match, R7

    spill = ai->level;
    cnt = *alias;
    fixed = &ai->level;
    cnt = *(volatile int *) &cnt;    //! R17 match
    cnt = *(volatile int *) &ai->level;    //! R17 match
    cnt = cnt;    //! R17 match
    ai->level = ai->level;    //! R17 match
    if ((cnt = cnt) == 0) {    //! R17 match
        cnt = 1, cnt = cnt;    //! R17 match
        *fixed = *fixed;    //! R17 match
        ai->other_ai[cnt + 1] = ai->other_ai[cnt + 1];    //! R17 match
    }
    ai->level = *fixed + 0;    //! R17 match
    ai->level = cnt * 1;    //! R17 match
    ai->level = cnt + NOTHING;
    return cnt;
}

/*
================
ai_AddPrevAlg

Empty blocks, bare semicolons, do ... while (0), probes
================
*/
void ai_AddPrevAlg(AI *ai)
{
    int i;

    i = ai->level;
    if (i) {    //! R17 match
    }
    if (i) {
        i = 1;
    } else {    //! R17 match
        // nothing to do
    }
    if (i);    //! R17 match
    {    //! R17 match
    }
    ;    //! R17 match
    i = 2;;    //! R17 match
    do {    //! R17 match
        i = 3;
    } while (0);
    do i = 4; while (FALSE_VALUE);    //! R35
    ai->level = i;    // PROBE does this move the load?    //! R17 match
    /* probe */    //! R17 match
    i = 5;
    PERM_RANDOMIZE(i = 6;);    //! R17 match
    __asm__("");    //! R18 match
    asm("addiu $2, $2, 1");    //! R18 match
}

/*
================
ai_Invented
================
*/
static void ai_Invented(void)    //! R7
{
    int spare;    // unused in the original as well: the debug info lists it    //! R17 match
}

INCLUDE_ASM("ai/nonmatchings", ai_ChoiceRecType);    //! R18 match
