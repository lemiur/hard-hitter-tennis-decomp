// main.c -- examples for tools/rules.c: inline assembly the original had. Listed, not blocked.

#include "common.h"

/*
================
main_VoutFunc

The original ends in sync and ei, which no C statement gives
================
*/
int main_VoutFunc(int ca)
{
    __asm__ volatile("sync.l; ei");    //! R18
    return 0;
}
