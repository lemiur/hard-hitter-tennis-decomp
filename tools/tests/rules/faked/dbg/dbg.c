// dbg.c -- examples for tools/rules.c: the original tests another variable at this place

#include "common.h"

/*
================
DBG_Err
================
*/
void DBG_Err(char *str, void *var1, void *var2, void *var3)
{
    if (var1) {    //! R17 match
        // nothing under this test in the release
    } else {    //! R17 match
        // nothing under this test in the release
    }
}
