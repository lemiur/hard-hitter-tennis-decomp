// movie_in.h -- examples for tools/rules.c: inline functions of a header in the folder of the file that includes it

#ifndef MOVIE_IN_H
#define MOVIE_IN_H

#include "common.h"

/*
================
voBufIsEmpty
================
*/
static inline int voBufIsEmpty(VoBuf *f)
{
    return f->count == 0;
}

/*
================
voBufGetTag
================
*/
static inline int voBufGetTag(VoBuf *f)
{
    return !voBufIsEmpty(f) ? (f->write - f->count + 5) % 5 : -1;
}

/*
================
voBufDecCount
================
*/
static inline void voBufDecCount(VoBuf *f)
{
    if (f->count > 0) {
        f->count--;
    }
}

#endif
