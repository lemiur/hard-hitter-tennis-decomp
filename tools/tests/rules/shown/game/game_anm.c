// game_anm.c -- examples for tools/rules.c: `||` and float tests, which leave something without an else

#include "common.h"

/*
================
game_AnimIsMove
================
*/
int game_AnimIsMove(Game *game, int plyr_no)
{
    float x;
    float y;
    float d;

    if (game->plyr[plyr_no].stat == 1 || game->plyr[plyr_no].swing_cnt) {    //! R17
        // nothing under this test in the release
    }

    x = game->pad[plyr_no].ax;
    y = game->pad[plyr_no].ay;
    d = x * x + y * y;
    d = sqrtf(d);
    if (d > 64.0f) {
        return 1;
    }
    return 0;
}

/*
================
game_CheckStayShot
================
*/
BOOL game_CheckStayShot(PANM *panm)
{
    float d;
    int to_hit_time;    // unused in the original as well: the debug info lists it

    d = panm->shot.rest_dist.x * panm->plyr->fore_sgn * (panm->plyr->save.lefty ? -1.0f : 1.0f) * (panm->plyr->end ? -1.0f : 1.0f);
    if (panm->shot.level == 1 && panm->shot.speed < 1.0f) {
        d *= 2.0f;
    }
    if ((d >= 0.0f && d < 0.2f) || (d < 0.0f && d > -0.3f)) {
        if (d > 0.0f) {    //! R17
            // nothing under this test in the release
        }
        panm->lock.stay = 1;
        return 1;
    }
    return 0;
}
