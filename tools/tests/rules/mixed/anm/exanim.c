// exanim.c -- examples for tools/rules.c: a header that isn't included

#include "types.h"

/*
================
ExAnimSystemInit
================
*/
RwBool ExAnimSystemInit(void)
{
    RwInt32 i;

    i = ai_AlgBsIdle(0);    //! R25
    return i;
}
