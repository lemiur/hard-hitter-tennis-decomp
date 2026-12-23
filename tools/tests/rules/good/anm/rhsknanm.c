// rhsknanm.c -- examples for tools/rules.c: C's struct inheritance, and what follows a struct in memory

#include "common.h"

/*
================
RhSkinAnimSkinGet

An RpClump starts with an RwObject, so the cast is how RenderWare does inheritance. The data behind a header has no
member to name.
================
*/
RhSkinAnimSkin *RhSkinAnimSkinGet(RpClump *clump)
{
    RwInt32 i;
    RpSkin *skin;

    i = ((RwObject *) clump)->type;
    skin = *(RpSkin **) ((RwUInt8 *) clump + sizeof(RpClump));
    if (i) {
        skin = (RpSkin *) (clump + 1);
    }
    return skin;
}
