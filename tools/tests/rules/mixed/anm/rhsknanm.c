// rhsknanm.c -- examples for tools/rules.c: what is worth a look but blocks nothing

#include "common.h"

#ifndef DEMO
#if 0    //! R37
int nothing;
#endif
#endif

typedef struct {
    RwObject object;
    int more;
} HeadedObject;    //! R1

int strange_helper(int a);    //! R25

/*
================
RhSkinAnimSkinGet

A unit's own struct that inherits by its first member is a design, not a second view of RwObject
================
*/
RhSkinAnimSkin *RhSkinAnimSkinGet(RpClump *clump)
{
    RwInt32 i;
    RpSkin *skin;

    i = ((HeadedObject *) clump)->object.type;
    skin = *(RpSkin **) ((RwUInt8 *) clump + 0x40);    //! R4
    return skin;
}
