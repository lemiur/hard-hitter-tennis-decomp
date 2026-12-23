// defs.h -- examples for tools/rules.c: the debug info gives vobuf.c this VoBuf, and names this file for UncAddr

#ifndef DEFS_H
#define DEFS_H

typedef struct {
    VoData *data;                                   // 0x0
    VoTag *tag;                                     // 0x4
    int write;                                      // 0x8
    int count;                                      // 0xC
    int size;                                       // 0x10
} VoBuf;    // 0x14 bytes

/*
================
UncAddr
================
*/
inline void *UncAddr(void *val)
{
    return (void *) (((int) val & 0xFFFFFFF) | 0x20000000);
}

#endif
