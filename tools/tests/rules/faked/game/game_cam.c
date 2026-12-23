// game_cam.c -- examples for tools/rules.c: the original has an unused load, but not the one of this statement

#include "common.h"

static GameCalgPr game_calg_trng_pr[11];

/*
================
game_CalgCoach

The test is the original's, but lacks its comment
================
*/
void game_CalgCoach(Calg *calg)
{
    Game *game;
    GameCalgPr *pr;
    MagVec v;
    float dry;

    game = calg->ptr[0];
    if (calg->mode == 0) {
        pr = &game_calg_trng_pr[game->rply_fixed_cam_idx];
        dry = game->panm[1].rot.cur;
        Magvec_RotateY(&v, (MagVec *) pr, dry);
        RwV3dAdd(&calg->cam->p, &v, &game->plyr[1].p);
        calg->cam->r = pr->r;
        calg->cam->r.y += dry;
        calg->wk[0] = pr->pan_ok;

        calg->mode++;
    }
    if (calg->wk[0] == 0.0f) {    //! R17 match
    }
}

/*
================
game_CalgReplayB5

The original has this load two statements earlier
================
*/
void game_CalgReplayB5(Calg *calg)
{
    Game *game;
    PLYR *plyr;
    MagVec v;    // unused in the original as well: the debug info lists it
    GameEvent *ev;

    game = calg->ptr[0];
    ev = &game->rply_event[game->rply_event_idx];
    plyr = &game->plyr[ev->plyr_no];
    CALG_SetCamByView(calg);
    if (calg->mode) {    //! R17 match
        // nothing under this test in the release
    } else {    //! R17 match
        // nothing under this test in the release
    }
}

/*
================
game_CalgReplayB7

Only calg->mode is loaded, so the second half of the test is made up
================
*/
void game_CalgReplayB7(Calg *calg)
{
    Game *game;
    PLYR *plyr;
    MagVec v;    // unused in the original as well: the debug info lists it
    GameEvent *ev;

    game = calg->ptr[0];
    ev = &game->rply_event[game->rply_event_idx];
    plyr = &game->plyr[ev->plyr_no];
    if (calg->mode && calg->timer) {    //! R17 match
        // nothing under this test in the release
    }

    CALG_SetCamByView(calg);
}

/*
================
game_CalgReplayD1

The original's one load can't show two tests
================
*/
void game_CalgReplayD1(Calg *calg)
{
    Game *game;
    PLYR *plyr;
    MagVec v;    // unused in the original as well: the debug info lists it
    GameEvent *ev;

    game = calg->ptr[0];
    if (calg->mode) {    //! R17 match
        // nothing under this test in the release
    } else {    //! R17 match
        // nothing under this test in the release
    }
    ev = &game->rply_event[game->rply_event_idx];
    plyr = &game->plyr[ev->plyr_no];
    if (calg->mode) {    //! R17
        // nothing under this test in the release
    } else {    //! R17
        // nothing under this test in the release
    }

    CALG_SetCamByView(calg);
}
