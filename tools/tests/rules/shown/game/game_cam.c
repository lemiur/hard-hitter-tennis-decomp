// game_cam.c -- examples for tools/rules.c: the first of a chain of tests, and one at the end of a function

#include "common.h"

static GameCalgPr game_calg_trng_pr[11];

/*
================
game_GetPlyr2dPos

The braces held a statement that left no code: the jump has the line of the `} else if`
================
*/
void game_GetPlyr2dPos(Calg *calg, PLYR *plyr, MagVec *dst, MagVec *src)
{
    Cam *cam;
    MagVec foot;
    MagVec head;
    MagVec p;
    MagVec p2;

    cam = calg->cam;
    p = *src;
    p.y += 0.0f;
    CAM_TransRWCoord(cam, &p2, &p);
    CAM_Trans2D(cam, &foot, &p2);
    if (calg->alg_no == 12) {    //! R17
        // nothing under this test in the release
    } else if (plyr->is_server && plyr->end && (plyr->stat == 0 || plyr->stat == 1)) {
        p.y += 5.0f;
    } else {
        p.y += 2.5f;
    }
    CAM_TransRWCoord(cam, &p2, &p);
    CAM_Trans2D(cam, &head, &p2);
    if (fabsf(foot.y) > fabsf(head.y)) {
        *dst = foot;
    } else {
        *dst = head;
    }
}

/*
================
game_CalgCoach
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
    if (calg->wk[0] == 0.0f) {    //! R17
        // nothing under this test in the release
    }
}

/*
================
game_CalgReplayB5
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
    if (calg->mode) {    //! R17
        // nothing under this test in the release
    } else {    //! R17
        // nothing under this test in the release
    }

    CALG_SetCamByView(calg);
}
