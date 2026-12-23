// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

int utl_dmy_file_num;

int utl_GetTim2Bpp(int type)
{
    int bpp;

    switch (type) {
    case 1:
        bpp = 16;
        break;
    case 2:
        return -1;
    case 3:
        bpp = 32;
        break;
    case 4:
        bpp = 4;
        break;
    case 5:
        bpp = 8;
        break;
    }
    return bpp;
}

// Its static comes first in the file, so that tbl below does not start at the beginning of this file's own data
RpAtomic *UTL_AtomicAlphaChange(RpAtomic *atomic, int alpha)
{
    RpGeometry *geom;
    static int data;

    data = alpha;
    geom = atomic->geometry;
    geom->object.flags |= 0x40;
    RpGeometryForAllMaterials(geom, utl_AtomicAlphaChangeCallBack, &data);

    return atomic;
}

void UTL_ChangeTexClumpOne(RpClump *clump, char *old_name, char *new_name)
{
    static void *tbl[2];

    tbl[0] = old_name;
    tbl[1] = Rwutl_TexDictionaryFindNamedTexture(new_name);
    RpClumpForAllAtomics(clump, UTL_ChangeTexAtomicOne, tbl);
}
