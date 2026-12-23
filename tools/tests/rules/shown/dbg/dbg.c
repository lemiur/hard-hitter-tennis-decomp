// dbg.c -- examples for tools/rules.c: tests that the original has with nothing under them

#include "common.h"

/*
================
DBG_Err

A value is loaded and not used. Without the else nothing would be left
================
*/
void DBG_Err(char *str, void *var1, void *var2, void *var3)
{
    if (str) {    //! R17
        // nothing under this test in the release
    } else {    //! R17
        // nothing under this test in the release
    }
}
