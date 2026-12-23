// game_anm.c -- examples for tools/rules.c: tests that only the release of 2001 shows, by the list in older-tests.csv

#include "common.h"

/*
================
game_AnmDummy
================
*/
void game_AnmDummy(void)
{
    return;

    game_AnmDummy();    //! R17 match
}

/*
================
game_CheckGood
================
*/
int game_CheckGood(Game *game, PANM *panm, int fore)    //! R17 match
{
    PLYR *plyr;
    int i;
    int index;
    int level;
    int value;
    int fore2;
    int height;
    int max_height;
    int tmp_frame;
    GameAnimShotData data;
    MagVec tmp2;

    plyr = panm->plyr;
    if (panm->shot.hit_time < game->ball.time + 30.0f) {
        return 1;
    }
    if (panm->shot.type == 2 || panm->shot.approach || panm->shot.pickup || panm->shot.special) {
        return 1;
    }

    value = 0;
    panm->lock.front_run = 0;
    level = 1;

    fore2 = fore != 2 ? fore : 0;
    for (i = 0; i < 4; i++) {
        value = 0;
        height = game_AnmGetShotHeightY(game, plyr->no, panm->shot.type, fore2, i);
        if (height < 0) {
            value = 1;
            break;
        }

        max_height = game_GetMaxHeightLevel(panm, panm->shot.type, 0);
        index = game_AnimGetShotIndex(panm, panm->shot.type, fore2, height, level);
        data = game_AnimGetShotData(panm, index);
        RwV3dAdd(&tmp2, &panm->plyr->p, &data.racket_pos);

        if (index < 0) {    //! R17 match
            // nothing under this test in the release; 2001, line 1998: "--- 3\n"
        }

        game_AnimSetShotParam(game, panm, index, level, fore2, height, max_height, FALSE);

        tmp_frame = game_AnimCheckMakeShiftMove(game, plyr->no, panm->shot.type, 1, 1);
        if (tmp_frame >= 0) {
            panm->lock.side_step = 0;
            break;
        }

        value = 1;
    }

    if (value == 0) {
        plyr->fore_sgn = fore2 == 0 ? 1 : -1;
    }
    return value;
}

/*
================
game_AnmCheckCrash
================
*/
int game_AnmCheckCrash(Game *game, int plyr_no)
{
    PANM *panm;
    PLYR *plyr;
    BALL *ball;
    int j;
    int index;

    panm = &game->panm[plyr_no];
    plyr = panm->plyr;

    ball = &game->antcp_ball[game->ball.time];
    for (j = game->ball.time; j < game->antcp_time; j++, ball++) {
        if (ball->p.z * END_SIGN(panm->plyr) > 0.0f) {
            if (fabs(ball->p.z) >= fabs(plyr->p.z)) {
                break;
            }
        }
    }

    if (j < 15 && ball->bound_cnt == 0 && ball->p.y < plyr->save.height * 1.15f
            && fabsf(plyr->p.x - ball->p.x) < 0.5f) {
        panm->shot.hit_time = j;

        panm->shot.type = 1;
        panm->shot.hit_pos = ball->p;
        if (panm->shot.hit_pos.y > plyr->save.height * 1.15f * 0.7f) {
            index = game_anim_index_crash[0];
        } else {
            index = game_anim_index_crash[1];
        }

        if (index <= 0) {    //! R17 match
            // nothing under this test in the release; 2001, line 2054: "--- 12\n"
        }
        game_AnimSetShotParam(game, panm, index, 0, 0, 0, 0, FALSE);
        panm->shot.crash = 2;

        return 1;
    }
    return 0;
}
