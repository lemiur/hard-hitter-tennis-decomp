// cdrom.c -- examples for tools/rules.c: what is worth a look but blocks nothing

#include "common.h"

int Cdrom_Empty();    //! R25

/*
================
Cdrom_InitFileSystem

A file header read through void *: the debug info has no struct for it
================
*/
void Cdrom_InitFileSystem(void *buf, int size)
{
    int i;

    i = *(int *) ((char *) buf + 4);    //! R4
    size = !!i;    //! R17
    i = (int) size;    //! R19
    i;    //! R17
    if (0) {    //! R17
        i = 1;
    }
    {    //! R17
        size = 1;
    }
    {    // match looks at these
        int k;    //! R7

        k = i;
        size = k;
    }
    if (i)
        size = 3;    //! R35
    else
        size = 4;    //! R35
    for (i = 0; i < 4; i++)
        size += i;    //! R35
    Cdrom_Unheard(size);    //! R25
    Cdrom_Unheard(i);
    Cdrom_Invented();    //! R25
    Cdrom_Empty();    //! R25
}

int Cdrom_IsDummyFile(char *fname)    //! R33, R7
{
    int i;
    short tbl;    //! R6
    extern int Cdrom_Hidden(void);    //! R25

    i = tbl;
    return Cdrom_Hidden() + i + *fname;
}

/*
================
Cdrom_ReadMrgFile2
================
*/
int Cdrom_ReadMrgFile2(char *name, void *buf, int size)    //! R25
{
    return 0;
}

/*
================
Cdrom_Invented
================
*/
static void Cdrom_Invented(void)    //! R7
{
}

/*
================
ai_GetServer
================
*/
PLYR *ai_GetServer(AI *ai)    //! R15
{
    return ai->plyr;
}
