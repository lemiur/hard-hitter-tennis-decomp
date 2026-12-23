// main.c -- examples for tools/rules.c: assembly that stands in for C

#include "common.h"

/*
================
main_VoutFunc

The original has sync and ei, but that doesn't cover the rest of the function
================
*/
int main_VoutFunc(int ca)
{
    __asm__(".word 0x0000040F, 0x42000038");    //! R18 match
    __asm__("addiu $sp, $sp, -32\n sync.l\n jr $ra");    //! R18 match
    return 0;
}
