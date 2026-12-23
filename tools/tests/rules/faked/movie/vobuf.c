// vobuf.c -- examples for tools/rules.c: the file has its own version of the type, but not this one

#define VoBuf SharedVoBuf    // types.h has the other files' VoBuf
#include "common.h"
#undef VoBuf

typedef struct {
    VoData *data;                                   // 0x0
    VoTag *tag;                                     // 0x4
    int write;                                      // 0x8
    int number;                                      // 0xC
    int size;                                       // 0x10
} VoBuf;    //! R1 match

inline void *UncAddr(void *val);
void voBufReset(VoBuf *f);
void viBufReset(ViBuf *f);    //! R25

/*
================
UncAddr
================
*/
inline void *UncAddr(void *val)    //! R15
{
    return (void *) (((int) val & 0xFFFFFFF) | 0x20000000);
}

/*
================
voBufReset
================
*/
void voBufReset(VoBuf *f)
{
    f->number = 0;
    f->write = 0;
}
