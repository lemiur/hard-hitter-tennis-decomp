#include "common.h"

extern int main_fps;    //! R2 match

typedef struct { int a; int b; } AI;    //! R1 match

/*
================
ai_GetServer
================
*/
PLYR *ai_GetServer(AI *ai)
{
    int tmp;    //! R17 match

    // NOTE: the original has this
    if (ai->plyr->is_server) {    //! R17 match
    }
    // R36: kept
    ai->level = ai->level;    //! R17 match
    // BUG: shipped like this
    ;    //! R17 match
    do {    //! R17 match
        if (ai->level) {
            break;
        }
    } while (0);
    return *(PLYR **) ((char *) ai + 4);    //! R4 match
}

void ai_ChoiceRecType(AI *ai)    //! R33
{
    volatile int k = 0;    //! R17 match
    int n = *(int *) ((unsigned int) ai + 0x10) + 0;    //! R17 match, R4 match, R7

    __asm__("nop");    //! R18 match
    *(int *) &((u_char *) ai)[8] = n * 1;    //! R17 match, R4 match
}
