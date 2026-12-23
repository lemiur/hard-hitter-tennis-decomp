// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

void game_SetArcadeEnemy(Game *game)
{
    int i;

    i = game->plyr[0].save.face;
    if (i < 0 || i >= 17) {
        game->plyr[1].chara_no = 63;
        return;
    }
    game->plyr[1].chara_no = 5;
    game->cort.type = 2;
}
