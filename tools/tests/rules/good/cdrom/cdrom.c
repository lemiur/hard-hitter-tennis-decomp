// cdrom.c -- examples for tools/rules.c: byte pointers over data that has no struct. Nothing here may be reported.

#include "common.h"

/*
================
Cdrom_GetMrgFilePtr
================
*/
void *Cdrom_GetMrgFilePtr(int idx)
{
    char *p;

    p = Cdrom_GetMrgFilePtr(idx - 1);
    return p + *(int *) (p + idx * 32 + 16) + *(int *) (p + 4);
}

/*
================
Cdrom_MrgFileGetName
================
*/
char *Cdrom_MrgFileGetName(int idx)
{
    char *p;

    p = (char *) ((u_int) p | 0x20000000);
    p = (char *) ((u_int) p + 0x20000000);
    return p + 16;
}
