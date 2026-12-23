// cdrom.c -- examples for tools/rules.c: planted violations with a comment that claims they are genuine

#include "common.h"

/*
================
Cdrom_InitFileSystem

R36, BUG, NOTE: whatever the comments say
================
*/
void Cdrom_InitFileSystem(void *buf, int size)
{
    int i;
    volatile int *spy;    //! R7

    i = 0;
    spy = (volatile int *) &size;    //! R17 match
    do {    //! R17 match
        if (i) {
            break;
        }
        size = *spy;
    } while (0);
    if (i == 9) {
        size = 9;
    };    //! R17 match
    // R36: the original has a test with nothing under it
    if (size) {    //! R17 match
    }
    size = size;    /* BUG: original assigns the wrong variable */    //! R17 match
    // NOTE: the original has this
    {    //! R17 match
    }
}
