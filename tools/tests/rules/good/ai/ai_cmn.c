// ai_cmn.c -- examples for tools/rules.c: genuine code. Nothing here may be reported. None of it is the game's source.

#include "common.h"

#define FRAMES 60
#define SWAP(a, b, t) do { t = a; a = b; b = t; } while (0)
#define DBG_PRINT(x)
#define FIELD_OFFSET(type, member) ((int) &((type *) 0)->member)
#define RWPLUGINOFFSET(_type, _base, _offset) ((_type *) ((RwUInt8 *) (_base) + (_offset)))

/*
================
ai_SetHitTime

Empty loop bodies, empty statements after a label, and the idioms of the time
================
*/
int ai_SetHitTime(AI *ai)
{
    int cnt;
    float z;

    cnt = 60 * 1;
    while (--cnt) {
    }
    for (cnt = 0; ai->think_type; cnt++);
    while (cnt++ < 4) {
        ;
    }
    z = 0.0f;
    DBG_PRINT(("cnt %d", cnt));
    if (cnt > 3) {
        z += 0.0f;
        goto done;
    }
    switch (cnt) {
    case 0:
    case 1:
        z = 1.0f * z;
        break;
    case 2:
        ;
    default:
        break;
    }
done:
    ;
    ai->power = z;
    return cnt;
}

/*
================
ai_GetHitDistX

A series of indices, chained assignments, a do loop with a real condition
================
*/
float ai_GetHitDistX(AI *ai)
{
    int cnt;
    float z;

    cnt = 0;
    do {
        ai_SetHitTime(ai + cnt * 2 + 0);
        ai_SetHitTime(ai + cnt * 2 + 1);
        cnt++;
    } while (cnt < 7);
    for (;;) {
        if (!(cnt = ai->level)) {
            break;
        } else if (cnt == FRAMES * 1) {
            continue;
        } else {
            z = 0;
        }
    }
    ai->tgt_x = ai->tgt_z = z;
    cnt = cnt + 1;
    cnt = cnt == 3;
    ai->other_ai[cnt] = ai->other_ai[cnt + 1];
    if ((cnt = cnt - 1) == 0) {
        ai->plyr = ai->plyr->pair;
    }
    return z;
}

/*
================
ai_AddPrevAlg

A macro with do ... while (0), a plugin offset held in a variable, a member's offset
================
*/
void ai_AddPrevAlg(AI *ai)
{
    int i;

    i = FIELD_OFFSET(AI, power);
    SWAP(ai->tgt_x, ai->tgt_z, ai->power);
    *RWPLUGINOFFSET(int, ai, i) = 0;
    *(int *) ((char *) ai + i * 4) = 0;
}
