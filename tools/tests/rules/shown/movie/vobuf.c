// vobuf.c -- examples for tools/rules.c: a header of its own with another version of a type, and a function that functions.h
// can't declare

#define VoBuf SharedVoBuf    // types.h has the other files' VoBuf
#include "common.h"
#undef VoBuf
#include "defs.h"

void voBufReset(VoBuf *f);

/*
================
voBufReset
================
*/
void voBufReset(VoBuf *f)
{
    f->count = 0;
    f->write = 0;
}
