// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

static RwCamera *cam_rw_ary[256];
static int cam_num;

int CAM_TermMdul(void)
{
    int i;
    int err;

    err = 0;
    for (i = cam_num - 1; i >= 0; i--) {
        if (!RwCameraDestroy(cam_rw_ary[i])) {
            err = 1;
        }
    }
    return err;
}
