#include "common.h"

/*
================
game_DeleteFmSprite
================
*/
void game_DeleteFmSprite(Game *game)
{
    int i;    //! R7

    for (i = 0; fm_sprdata[i].spr_id != 0 && i < 4; i++) {
    }
    while (sceGsSyncV(0) == 0)    //! R25
        ;
    game->form_clump = NULL;
}
