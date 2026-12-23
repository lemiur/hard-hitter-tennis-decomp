// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

SKINANIMDATA *SkinAnimLoad(RwChar *filename)
{
    SKINANIMDATA *ret;

    for (;;) {
        RpSkinAnim *skinanim;

        skinanim = RpSkinAnimRead(filename);
        ret = SkinAnimCompCompressCreate(skinanim);
        RpSkinAnimDestroy(skinanim);

        if (ret) {
            return ret;
        }
    }
}
