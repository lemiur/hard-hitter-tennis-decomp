// vibuf.c -- examples for tools/rules.c: a call to a function of a header that isn't included

#include "common.h"

/*
================
viBufCount
================
*/
int viBufCount(ViBuf *f)    //! R7
{
    return voBufGetTag((VoBuf *) f);    //! R25
}
