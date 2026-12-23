// movie_in.h -- examples for tools/rules.c: a header next to the source file is checked like the source file

#ifndef MOVIE_IN_H
#define MOVIE_IN_H

#include "common.h"

typedef struct {
    int write;
    int count;
} VoBuf2;    //! R1

/*
================
voBufIsEmpty
================
*/
static inline int voBufIsEmpty(VoBuf *f)
{
    return f->count == 0;
}

static inline void voBufDecCount(VoBuf *f)    //! R33
{
    int tmp;    //! R17 match

    if (f->count == 3) {    //! R17 match
        // nothing under this test in the release
    }
    if (!(f->count > 0)) {    //! R17 match
        // nothing under this test in the release
    } else {
        f->count--;
    }
}

/*
================
voBufGetTag
================
*/
static inline int voBufGetTag(VoBuf *f)    //! R15
{
    if (f->write) {    //! R17 match
#ifdef DEBUG
        printf("write");
#endif
    }
    return !voBufIsEmpty(f) ? (f->write - f->count + 5) % 5 : -1;
}

/*
================
movie_Size2Exp

The original has it in disp.c
================
*/
static inline int movie_Size2Exp(int n)    //! R15, R25, R7
{
    return n;
}

#endif
