// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

static void game_MakeIcon(int no)
{
    static char str[256];
    RpClump *clump[4];    // unused in the original as well: the debug info lists it and the stack frame has room for it
    RpAtomic *atom[4];    // unused as well
    RpGeometry *geo[4];    // unused as well
    RpMorphTarget *mrp[4];    // unused as well
    RwTexCoords *txc[4];    // unused as well
    RpMaterial **mat[4];    // unused as well
    int tri_num[4];    // unused as well
    RwV3d *v;    // unused as well
    RwRGBA *col;    // unused as well
    int i;    // unused as well
    int j;    // unused as well
    int k;    // unused as well
    int mi;    // unused as well
    int n;    // unused as well
    int ic;    // unused as well
    int fd;    // unused as well
    int len;    // unused as well
    int num;    // unused as well
}

void game_ChkChargeDispSw(Game *game)
{
    int i;
    int j;

    j = game->plyr_num - game->cpu_num < 1 ? 1 : game->plyr_num - game->cpu_num;
    for (i = 0; i < j; i++) {
        if (!((IPT_pad[i].btn & 0xC) != 12 || !(IPT_pad[i].btn_e & 0xC))) {
            game->hide_mentality_flag ^= 1;
            break;
        }
    }
}
