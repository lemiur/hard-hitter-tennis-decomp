// disp.c -- examples for tools/rules.c: loadImage stands after its caller, as in the executable but not in the source

#include "movie_in.h"

static inline void loadImage(Display *d, int idx);

/*
================
MovieToRaster
================
*/
void MovieToRaster(void)
{
    int voidx;

    if (movie->status >= 2 && movie->status < 5) {
        voidx = voBufGetTag(&movie->voBuf);
        if (voidx >= 0) {
            loadImage(&movie->display, voidx);
        }
    }
}

/*
================
loadImage
================
*/
static inline void loadImage(Display *d, int idx)    //! R15
{
    RwInt32 stride;
    RwUInt8 *dp;
    RwUInt8 *dp2;
    RwUInt8 *sp;
    RwInt32 i;
    RwInt32 j;

    sp = movie->voData[idx];
    dp = RwRasterLock(d->BgRaster, 0, rwRASTERLOCKWRITE);
    stride = RwRasterGetStride(d->BgRaster);

    for (i = 0; i < d->image_w / 16; i++) {
        dp2 = dp;
        for (j = 0; j < d->image_h; j++) {
            memcpy(dp, sp, 16 * 4);
            dp += stride;
            sp += 16 * 4;
        }
        dp = dp2;
        dp += 16 * 4;
    }
    RwRasterUnlock(d->BgRaster);
    voBufDecCount(&movie->voBuf);
}
