// game_sht.c -- the shooting mode: balloons float over the far court, and the player bursts them with the ball
//
// Twelve stages, each with its own arrangement of balloons. A balloon bursts when its damage reaches 3. It starts with 0, 1
// or 2, so a green one takes three hits, a yellow one two and a red one a single hit. A ball has one hit, two if the shot
// was powerful and four if it was a smash (acount), and the more balloons it bursts, the more each of them counts (dcount).
// The player gets back every ball that hits something (add_ball), and one more ball for each stage.
//
// lwsh->rno[0] is the step: 0 to 2 play, 3 the stage is done, 4 no balls are left, 5 all stages are done.

#include "common.h"

static LocalWork_Shooting localwork_shooting;
static LocalWork_Shooting *lwsh = &localwork_shooting;

/*
================
game_InitShootingModeWork
================
*/
void game_InitShootingModeWork(Game *game)
{
    int i;

    memset(&localwork_shooting, 0, sizeof(localwork_shooting));

    lwsh->stage = 0;

    lwsh->odd_ball = 5;

    MEM_SetType2(47);
    game->score.plyr_num = game->plyr_num = 1;

    game->plyr[0].team = 0;
    game->plyr[1].team = 1;

    game->plyr[0].is_cpu = 0;
    game->plyr[1].is_cpu = 0;

    game->cpu_num = 0;
    game->plyr_ptn = 1;

    game->is_singles = 1;
    game->score.total_set = 1;
    game->score.set_compo = 0;

    game->plyr[0].chara_no = 9;

    game->plyr[1].chara_no = 5;

    game->cort.type = 11;
    for (i = 0; i < game->plyr_num; i++) {
        game->plyr[i].save.face = game->plyr[i].chara_no;
    }
    game->mini_score = 0;

    MEM_ReturnType2();
}

// the last one ends the list
GameMenuSpriteData sh_sprdata[] = {
    { 1, "sh_bg01", NULL, 1 },
    { 1, "sh_bg02", NULL, 1 },
    { 1, "sh_bg03", NULL, 1 },
    { 1, "sh_bg04", NULL, 1 },
    { 4, "sh_sp01", NULL, 1 },
    { 4, "sh_sp02", NULL, 1 },
    { -1, "", NULL, 1 }
};

/*
================
game_ReadShMrgFile

Loads the file with the pictures and layouts of this mode
================
*/
void game_ReadShMrgFile(void)
{
    Cdrom_ReadMrgFile(game_GetDirFileName("shooting.mrg"), 0x100000);

    game_SetMrgfileAddress(Cdrom_GetMrgFileTopAdr());
}

/*
================
game_SetShSprite

Takes the layouts, the pictures and the balloons from the loaded file: 0 is the whole balloon, 1 to 5 how it bursts
================
*/
void game_SetShSprite(Game *game)
{
    MagCol col = { 0, 0, 0, 255 };

    game_SetupSprite(sh_sprdata);
    game->shooting_title_gid = Layout_SetData(Cdrom_GetMrgFileAdr("st_lay.lbn"), "sh_lay0");
    Layout_SetDispGroup(game->shooting_title_gid);
    game->shooting_game_gid = Layout_SetData(Cdrom_GetMrgFileAdr("sg_lay.lbn"), "sg_lay0");
    Layout_SetUndispGroup(game->shooting_game_gid);
    game->shooting_result_gid = Layout_SetData(Cdrom_GetMrgFileAdr("sr_lay.lbn"), "sr_lay0");
    Layout_SetUndispGroup(game->shooting_result_gid);
    game->shooting_allclear_gid = Layout_SetData(Cdrom_GetMrgFileAdr("sc_lay.lbn"), "sc_lay0");
    Layout_SetUndispGroup(game->shooting_allclear_gid);

    game->balloon[0] = UTL_ReadClump("cdrom0:/menu/balloon0.dff");
    game->balloon[1] = UTL_ReadClump("cdrom0:/menu/balloon1.dff");
    game->balloon[2] = UTL_ReadClump("cdrom0:/menu/balloon2.dff");
    game->balloon[3] = UTL_ReadClump("cdrom0:/menu/balloon3.dff");
    game->balloon[4] = UTL_ReadClump("cdrom0:/menu/balloon4.dff");
    game->balloon[5] = UTL_ReadClump("cdrom0:/menu/balloon5.dff");
    game->balloon_shadow = UTL_ReadClump("cdrom0:/menu/balloon0.dff");

    UTL_ChangeColor(game->balloon_shadow, &col);

    Cdrom_ReleaseMrgFile();
    game_ShootingInitLight(game);

    game_InitLobster(game);
}

/*
================
game_DispShSprite

The balls left, the stage and the score, and the messages for the start of a stage and the end of the game
================
*/
void game_DispShSprite(Game *game)
{
    static char *ssc[10] = { "ssc_0", "ssc_1", "ssc_2", "ssc_3", "ssc_4", "ssc_5", "ssc_6", "ssc_7", "ssc_8", "ssc_9" };
    static char *s_[10] = { "s_0", "s_1", "s_2", "s_3", "s_4", "s_5", "s_6", "s_7", "s_8", "s_9" };
    static char *s_num[10] =
            { "s_num0", "s_num1", "s_num2", "s_num3", "s_num4", "s_num5", "s_num6", "s_num7", "s_num8", "s_num9" };
    static char *r_[10] = { "r_0", "r_1", "r_2", "r_3", "r_4", "r_5", "r_6", "r_7", "r_8", "r_9" };
    int i;
    LayObj *parent;
    LayObj *obj;
    int tmp;
    int tmp2;
    char str[128];    // unused in the original as well: the debug info lists it and the stack frame has room for it

    if (!lwsh->allclear) {
        Layout_SetDispGroup(game->shooting_game_gid);
    }
    Layout_GetLayObj_NN("sg_lay0", "sg_lay1", 0)->disp = 0;
    Layout_GetLayObj("sg_lay0", 2)->disp = 0;
    Layout_GetLayObj("sg_lay0", 3)->disp = 0;

    tmp = lwsh->odd_ball;
    parent = Layout_GetLayObj_NN("sg_lay0", "sg_lay3", 0);
    obj = Layout_GetLayObj_P(parent, 1);
    Layout_ChangeLayout_Parts(obj, r_[tmp / 10]);
    obj->disp = tmp / 10 != 0;
    obj = Layout_GetLayObj_P(parent, 2);
    Layout_ChangeLayout_Parts(obj, r_[tmp % 10]);
    obj->disp = 1;

    tmp = lwsh->stage + 1;
    parent = Layout_GetLayObj_NN("sg_lay0", "sg_lay5", 0);
    obj = Layout_GetLayObj_P(parent, 1);
    Layout_ChangeLayout_Parts(obj, r_[tmp / 10]);
    obj->disp = tmp / 10 != 0;
    obj = Layout_GetLayObj_P(parent, 2);
    Layout_ChangeLayout_Parts(obj, r_[tmp % 10]);
    obj->disp = 1;

    parent = Layout_GetLayObj_NN("sg_lay0", "sg_lay4", 0);
    tmp = lwsh->score;
    tmp2 = 10000;
    for (i = 0; i < 5; i++) {
        obj = Layout_GetLayObj_P(parent, i + 1);
        Layout_ChangeLayout_Parts(obj, ssc[tmp / tmp2 % 10]);
        if (i < 4 && tmp2 > lwsh->score) {
            obj->disp = tmp / tmp2 % 10 != 0;
        } else {
            obj->disp = 1;
        }
        tmp %= tmp2;
        tmp2 /= 10;
    }

    parent = Layout_GetLayObj_NN("sg_lay0", "sg_lay1", 0);
    if (lwsh->stage_disp) {
        parent->disp = 1;
        tmp = lwsh->stage + 1;
        obj = Layout_GetLayObj_P(parent, 1);
        Layout_ChangeLayout_Parts(obj, s_[tmp / 10]);
        obj->disp = 1;
        obj = Layout_GetLayObj_P(parent, 2);
        Layout_ChangeLayout_Parts(obj, s_[tmp % 10]);
        obj->disp = 1;
        if (--lwsh->stage_disp_count < 0) {
            lwsh->stage_disp = 0;
        }
    } else {
        parent->disp = 0;
    }

    parent = Layout_GetLayObj("sg_lay0", 3);
    if (lwsh->gameover_disp) {
        parent->disp = 1;
    } else {
        parent->disp = 0;
    }
}

/*
================
game_DeleteShSprite
================
*/
void game_DeleteShSprite(Game *game)
{
    int i;

    game_EraseSprite(sh_sprdata);
    Layout_TermData();

    for (i = 0; i < 6; i++) {
        if (game->balloon[i]) {
            Rwutl_ClumpDestroy(game->balloon[i]);
            game->balloon[i] = NULL;
        }
    }
    if (game->balloon_shadow) {
        Rwutl_ClumpDestroy(game->balloon_shadow);
        game->balloon_shadow = NULL;
    }

    game_TermLobster(game);
}

/*
================
game_InitShootingStage

Sets up the balloons of the current stage
================
*/
void game_InitShootingStage(Game *game)
{
    static int max_dat[12] = { 1, 4, 4, 5, 9, 8, 4, 8, 5, 9, 8, 4 };
    int i;
    int max;
    int stage;
    Shooting_Target *tar;

    stage = lwsh->stage;
    max = max_dat[stage];

    for (i = 0; i < 16; i++) {
        tar = &lwsh->target[i];
        tar->active = 0;
        tar->bang = 0;
        tar->anm_count = 0;
        tar->ang.x = 0.0f;
        tar->ang.y = 0.0f;
        tar->ang.z = 0.0f;
        tar->scale = 0.9f;
        tar->alpha = 0;
        tar->offy = 0.0f;
        tar->offy2 = 0.0f;
        tar->col[0] = tar->col[1] = tar->col[2] = tar->col[3] = tar->col[4] = tar->col[5] = 1.0f;
        tar->v.x = tar->v.y = tar->v.z = 0.0f;
        tar->cnt[0] = tar->cnt[1] = tar->cnt[2] = tar->cnt[3] = 0;
    }

    switch (stage) {
    case 0:
        tar = &lwsh->target[0];
        tar->active = 1;
        tar->pos.x = 0.0f;
        tar->pos.y = 0.0f;
        tar->pos.z = -8.0f;
        tar->yang = 0.0f;
        tar->damage = 0;
        tar->offy = 0.0f;
        break;
    case 1:    // the corners of a rectangle
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].yang = i % 10 * 20.0f;
            lwsh->target[i].damage = i / 2 != 0 ? 1 : 2;
        }
        lwsh->target[0].pos.x = -4.0f;
        lwsh->target[0].pos.z = -4.0f;
        lwsh->target[1].pos.x = 4.0f;
        lwsh->target[1].pos.z = -4.0f;
        lwsh->target[2].pos.x = -4.0f;
        lwsh->target[2].pos.z = -8.0f;
        lwsh->target[3].pos.x = 4.0f;
        lwsh->target[3].pos.z = -8.0f;
        break;
    case 2:    // a smaller rectangle
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].yang = i % 10 * 20.0f;
        }
        lwsh->target[0].pos.x = -2.0f;
        lwsh->target[0].pos.z = -4.0f;
        lwsh->target[0].damage = 0;
        lwsh->target[1].pos.x = 2.0f;
        lwsh->target[1].pos.z = -4.0f;
        lwsh->target[1].damage = 1;
        lwsh->target[2].pos.x = -2.0f;
        lwsh->target[2].pos.z = -7.0f;
        lwsh->target[2].damage = 1;
        lwsh->target[3].pos.x = 2.0f;
        lwsh->target[3].pos.z = -7.0f;
        lwsh->target[3].damage = 0;
        break;
    case 3:    // one behind the other
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].yang = i % 10 * 20.0f;
            lwsh->target[i].pos.x = i * 0.75f - 1.5f;
            lwsh->target[i].pos.z = (i + 1) * -2.0f + 1.0f;
            lwsh->target[i].damage = (i ^ 1) & 1;
        }
        break;
    case 4:    // three rows of three, which move sideways and back
        for (i = 0; i < max; i++) {
            tar = &lwsh->target[i];
            tar->active = 1;
            tar->yang = i % 10 * 20.0f;
            tar->pos.x = i % 3 * 3.0f - 3.0f;
            tar->pos.z = i / 3 * 3.0f - 9.0f;
            tar->damage = 2 - i / 3;
            if (i & 1) {
                tar->v.x = 0.005f;
            } else {
                tar->v.x = -0.005f;
            }
            tar->cnt[0] = 60;
        }
        break;
    case 5: {    // on a circle that turns
        float ang;

        ang = 0.0f;
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].yang = i % 10 * 20.0f;

            lwsh->target[i].pos.x = cos(ang * 3.14159f / 180.0f) * 4.0;
            lwsh->target[i].pos.z = sin(ang * 3.14159f / 180.0f) * 4.0 - 8.0;
            lwsh->target[i].damage = i % 3;
            lwsh->target[i].ang.y = ang;
            lwsh->target[i].r = 3.0f;
            ang += 45.0f;
        }
        break;
    }
    case 6:    // four in a slanting line
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].damage = i & 1;
        }
        lwsh->target[0].pos.x = 1.5f;
        lwsh->target[0].pos.z = -4.0f;
        lwsh->target[1].pos.x = 1.0f;
        lwsh->target[1].pos.z = -6.0f;
        lwsh->target[2].pos.x = 0.25f;
        lwsh->target[2].pos.z = -8.0f;
        lwsh->target[3].pos.x = -1.0f;
        lwsh->target[3].pos.z = -10.0f;
        break;
    case 7:    // two rows of four, which go to the right and come back on the left
        lwsh->target[0].pos.x = -9.0f;
        lwsh->target[1].pos.x = -4.5f;
        lwsh->target[2].pos.x = -0.0f;
        lwsh->target[3].pos.x = 4.5f;
        lwsh->target[4].pos.x = -6.75f;
        lwsh->target[5].pos.x = -2.25f;
        lwsh->target[6].pos.x = 2.25f;
        lwsh->target[7].pos.x = 6.75f;
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].pos.y = 0.0f;
            lwsh->target[i].pos.z = i / 4 * 4.0f - 8.0f;
            lwsh->target[i].yang = i % 10 * 20.0f;
            lwsh->target[i].damage = (i & 1) ? 1 : 2;
        }
        break;
    case 8:    // a zigzag line, each one higher than the one before
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].pos.x = i % 2 ? -0.75f : 0.75f;
            lwsh->target[i].pos.z = i * 2.0f - 4.0f - 6.0f;
            lwsh->target[i].yang = i % 10 * 20.0f;
            lwsh->target[i].damage = i % 3;
            lwsh->target[i].offy = i * 0.1f;
            lwsh->target[i].yang = i * 90;
        }
        break;
    case 9:    // two circles around a balloon
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].damage = 0;
        }
        lwsh->target[0].ang.y = 0.0f;
        lwsh->target[0].r = 0.0f;
        lwsh->target[1].ang.y = 0.0f;
        lwsh->target[1].r = 2.0f;
        lwsh->target[2].ang.y = 90.0f;
        lwsh->target[2].r = 2.0f;
        lwsh->target[3].ang.y = 180.0f;
        lwsh->target[3].r = 2.0f;
        lwsh->target[4].ang.y = 270.0f;
        lwsh->target[4].r = 2.0f;
        lwsh->target[5].ang.y = 0.0f;
        lwsh->target[5].r = 4.0f;
        lwsh->target[6].ang.y = 90.0f;
        lwsh->target[6].r = 4.0f;
        lwsh->target[7].ang.y = 180.0f;
        lwsh->target[7].r = 4.0f;
        lwsh->target[8].ang.y = 270.0f;
        lwsh->target[8].r = 4.0f;
        break;
    case 10:    // round a square: the fewer are left, the faster they go
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].damage = 0;
            lwsh->target[i].v.x = lwsh->target[i].v.z = 0.0f;
        }
        lwsh->target[0].pos.x = 0.0f;
        lwsh->target[0].pos.z = -9.0f;
        lwsh->target[0].cnt[0] = 0;
        lwsh->target[0].v.x = -0.01f;

        lwsh->target[1].pos.x = -4.0f;
        lwsh->target[1].pos.z = -9.0f;
        lwsh->target[1].cnt[0] = 0;
        lwsh->target[1].v.x = -0.01f;

        lwsh->target[2].pos.x = -4.0f;
        lwsh->target[2].pos.z = -5.0f;
        lwsh->target[2].cnt[0] = 1;
        lwsh->target[2].v.z = 0.01f;

        lwsh->target[3].pos.x = -4.0f;
        lwsh->target[3].pos.z = -1.0f;
        lwsh->target[3].cnt[0] = 1;
        lwsh->target[3].v.z = 0.01f;

        lwsh->target[4].pos.x = 0.0f;
        lwsh->target[4].pos.z = -1.0f;
        lwsh->target[4].cnt[0] = 2;
        lwsh->target[4].v.x = 0.01f;

        lwsh->target[5].pos.x = 4.0f;
        lwsh->target[5].pos.z = -1.0f;
        lwsh->target[5].cnt[0] = 2;
        lwsh->target[5].v.x = 0.01f;

        lwsh->target[6].pos.x = 4.0f;
        lwsh->target[6].pos.z = -5.0f;
        lwsh->target[6].cnt[0] = 3;
        lwsh->target[6].v.z = -0.01f;

        lwsh->target[7].pos.x = 4.0f;
        lwsh->target[7].pos.z = -9.0f;
        lwsh->target[7].cnt[0] = 3;
        lwsh->target[7].v.z = -0.01f;
        break;
    case 11:    // four in a row. The ball pushes them
        for (i = 0; i < max; i++) {
            lwsh->target[i].active = 1;
            lwsh->target[i].damage = 0;
            lwsh->target[i].v.x = 0.0f;
            lwsh->target[i].v.z = 0.0f;
        }
        lwsh->target[0].pos.x = -3.0f;
        lwsh->target[0].pos.z = -4.0f;
        lwsh->target[1].pos.x = -1.0f;
        lwsh->target[1].pos.z = -4.0f;
        lwsh->target[2].pos.x = 1.0f;
        lwsh->target[2].pos.z = -4.0f;
        lwsh->target[3].pos.x = 3.0f;
        lwsh->target[3].pos.z = -4.0f;
        break;
    }

    lwsh->target_count = max;

    lwsh->stage_disp = 1;
    lwsh->stage_disp_count = 120;

    lwsh->req_count = 240;
}

/*
================
game_ShootingExec

One frame of the game. req_count counts the frames to the next ball: four seconds from the player's shot, but at most one
more after its first bounce. The new ball comes from the far end towards the player, and its path is worked out in advance
================
*/
void game_ShootingExec(Game *game)
{
    static float bvz;
    BALL *ball;
    BALL *hb;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    PLYR *plyr;
    int i;
    int cnt;    // unused as well
    int cnt2;    // unused as well
    Tsk *tsk;    // unused as well
    int req;
    static MagVec fv = { -0.02f, 0.146f, 0.2f };
    static MagVec fp = { 1.95f, 0.88f, -12.0f };

    MEM_SetType2(47);

    switch (lwsh->rno[0]) {
    case 0:
        lwsh->rno[0]++;
        // fall through
    case 1:
        lwsh->rno[0]++;
        // fall through
    case 2:
        game->trng_tamadashi = 1;

        game_ShootingMoveTgt(game);

        game_ShootingCollisionTgt(game);

        req = 0;

        if (bvz > 0.0f && game->ball.v.z < 0.0f) {
            lwsh->req_count = 240;
        }
        bvz = game->ball.v.z;

        if (game->ball.v.z < 0.0f && game->ball.bound_cnt > 0) {
            if (lwsh->req_count > 60) {
                lwsh->req_count = 60;
            }
        }
        if (lwsh->req_count) {
            lwsh->req_count--;
            if (lwsh->req_count <= 0) {
                lwsh->req_count = 300;
                lwsh->ball_wait = 0;
                req = 1;
            } else if (lwsh->req_count == 10) {
                if (lwsh->odd_ball > 0) {
                    game_PlaySe(4001);
                }
            }
        }
        if (lwsh->ball_wait) {    // out of sight
            ball = &game->ball;
            ball->p.x = -20.0f;
            ball->p.y = ball->p.z = 0.0f;
        }

        if (req) {
            if (--lwsh->odd_ball < 0) {
                lwsh->odd_ball = 0;
                lwsh->gameover = 1;
            } else {
                lwsh->aflag = 1;
                lwsh->acount = -1;
                lwsh->add_ball = 1;

                ball = &game->ball;
                plyr = game->plyr;

                ball->p = fp;
                ball->pp = ball->p;
                ball->v = fv;

                {
                    static int cntcnt = 0;    // three heights in turn

                    switch (cntcnt) {
                    case 0:
                        Magvec_VectorRotateX(&ball->v, &ball->v, 0.0f);
                        break;
                    case 1:
                        Magvec_VectorRotateX(&ball->v, &ball->v, -5.0f);
                        break;
                    case 2:
                        Magvec_VectorRotateX(&ball->v, &ball->v, -10.0f);
                        break;
                    }
                    cntcnt++;
                    if (cntcnt >= 3) {
                        cntcnt = 0;
                    }
                    Magvec_RotateY(&ball->v, &ball->v, (plyr->p.x + 1.0f) * 3.0f);
                }

                SET_VECTOR(&ball->axis, 1.0f, 0.0f, 0.0f);
                ball->rs = 0.0f;
                BALL_InitShot(ball);
                ball->time = 0;
                ball->bound_in = 0;
                ball->let = 0;
                ball->slip = 0;
                ball->grav_k = 1.0f;
                ball->spin_type = 0;
                ball->shot_type = 0;
                SET_VECTOR(&ball->top_p, 0.0f, 0.0f, 0.0f);
                ball->stat = 4;

                ball->pv = ball->v;
                *game->antcp_ball = *ball;
                for (i = 1; i < 499; i++) {
                    game->antcp_ball[i] = game->antcp_ball[i - 1];
                    BALL_Move(&game->antcp_ball[i], 0.0f, 1, &game->cort);
                    if (game->antcp_ball[i].pre_bound_cnt == 0 && game->antcp_ball[i].bound_cnt > 0) {
                        ball->drop_p = game->antcp_ball[i].p;
                        ball->drop_time = i;
                    } else if (game->antcp_ball[i].bound_cnt >= 2) {
                        ball->drop2_p = game->antcp_ball[i].p;
                        ball->drop2_time = i;
                        ball->top_p = game->antcp_ball[i].top_p;
                        break;
                    }
                }

                game->antcp_ball[i].stat = 5;
                game->antcp_time = i;
                game->turn = 0;
                game->shot_cnt = 1;
                game->trng_ball_wait = 0;
                plyr->charge_cnt = game->plyr[0].charge_cnt_rec = 0;
                plyr->lock = 0;
                plyr->swing_cnt = 0;
                plyr->pre_bound_cnt = game->plyr[0].pre_bound_cnt = 0;
                plyr->stat = 4;
                game_NrtSetInfoOut(game, 0, 0, 0, 0);
                game->msc_ball_leftnum--;
                game->trng_ball_wait = 120;

                game_PlaySe(4002);
            }
        }
        if (lwsh->stageclear) {
            lwsh->rno[0] = 3;
        }
        if (lwsh->gameover) {
            lwsh->rno[0] = 4;
        }
        if (lwsh->allclear) {
            lwsh->rno[0] = 5;
        }
        break;
    case 3:
        if (lwsh->cnt[0] <= 0) {
            lwsh->odd_ball++;
        }
        if (lwsh->cnt[0]++ > 60) {
            lwsh->stage++;

            game_InitShootingStage(game);
            lwsh->ball_wait = 1;
            lwsh->stageclear = 0;
            lwsh->cnt[0] = 0;
            lwsh->rno[0] = 2;
        }
        break;
    case 4:
        lwsh->gameover_disp = 1;
        game->mini_score = lwsh->score;
        game->next_phase = 33;
        game->phase_after_replay = 39;
        game->shooting_result = 0;
        break;
    case 5:
        lwsh->gameover_disp = 0;
        game->mini_score = lwsh->score;
        game->next_phase = 33;
        game->phase_after_replay = 37;
        game->shooting_result = 1;
        break;
    case 6:
    case 7:
        break;
    }

    MEM_ReturnType2();
}

/*
================
game_ShootingNextScreen

What follows the last ball: the picture for all stages done, or the ranking
================
*/
void game_ShootingNextScreen(Game *game)
{
    Layout_SetUndispGroup(game->shooting_game_gid);

    if (lwsh->allclear) {
        Layout_SetDispGroup(game->shooting_allclear_gid);
    } else {
        Layout_SetDispGroup(game->shooting_result_gid);
    }
}

/*
================
game_ShootingDrwTgt

Draws the balloons, and while plyr->lock is set, a row of 16 fading balls that runs from the racket in the direction of
the stick
================
*/
void game_ShootingDrwTgt(Game *game)
{
    static int anm_dat[16] = { 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, -1 };
    MagVec p;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    MagVec r;    // unused as well
    MagVec s;
    int i;
    int t;    // unused as well
    char c;    // unused as well
    float k;
    float alpha;
    RpClump *cp;
    RpAtomic *at;
    static float sv_cnt = 0.0f;

    MEM_SetType2(47);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *) rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *) rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *) TRUE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *) TRUE);
    LGT_DisableAll();

    game_ShootingInitLight(game);
    LGT_Enable(game->mini_game_lgt[0]);
    LGT_Enable(game->mini_game_lgt[1]);
    LGT_Enable(game->mini_game_lgt[2]);

    for (i = 0; i < 16; i++) {
        Shooting_Target *tar;

        tar = &lwsh->target[i];

        if (tar->active) {
            // the colour changes slowly from green to yellow to red
            switch (tar->damage) {
            case 0:
                tar->col[0] = 0.0f;
                tar->col[1] = 0.2f;
                tar->col[2] = 0.0f;
                tar->col[3] = 0.1f;
                tar->col[4] = 0.5f;
                tar->col[5] = 0.1f;
                break;
            case 1:
                tar->col[0] += (0.2f - tar->col[0]) * 0.05;
                tar->col[1] += (0.2f - tar->col[1]) * 0.05;
                tar->col[2] += (0.0f - tar->col[2]) * 0.05;
                tar->col[3] += (0.5f - tar->col[3]) * 0.05;
                tar->col[4] += (0.5f - tar->col[4]) * 0.05;
                tar->col[5] += (0.1f - tar->col[5]) * 0.05;
                break;
            case 2:
            default:
                tar->col[0] += (0.2f - tar->col[0]) * 0.05;
                tar->col[1] += (0.0f - tar->col[1]) * 0.05;
                tar->col[2] += (0.0f - tar->col[2]) * 0.05;
                tar->col[3] += (0.5f - tar->col[3]) * 0.05;
                tar->col[4] += (0.1f - tar->col[4]) * 0.05;
                tar->col[5] += (0.1f - tar->col[5]) * 0.05;
                break;
            }
            LGT_SetColor(game->mini_game_lgt[0], tar->col[0], tar->col[1], tar->col[2]);
            LGT_SetColor(game->mini_game_lgt[1], tar->col[3], tar->col[4], tar->col[5]);

            if (lwsh->target[i].bang) {
                int tmp;

                tmp = anm_dat[lwsh->target[i].anm_count];
                cp = game->balloon[tmp];
                lwsh->target[i].anm_count++;

                tmp = anm_dat[lwsh->target[i].anm_count];
                if (tmp == -1) {
                    lwsh->target[i].active = 0;
                }
            } else {
                cp = game->balloon[0];
            }

            at = Rwutl_GetFirstAtomic(cp);
            if (lwsh->target[i].anm_count == 0) {
                float ttmp;

                switch (lwsh->target[i].damage) {
                case 0:
                    ttmp = 0.9f;
                    break;
                case 1:
                    ttmp = 1.0f;
                    break;
                case 2:
                    ttmp = 1.1f;
                    break;
                }
                if (ttmp > lwsh->target[i].scale) {
                    lwsh->target[i].scale += 0.01;
                }
                k = lwsh->target[i].scale;

                lwsh->target[i].alpha += 16;
                if (lwsh->target[i].alpha > 255) {
                    lwsh->target[i].alpha = 255;
                }
                alpha = lwsh->target[i].alpha;
            } else {
                k = lwsh->target[i].anm_count * 0.02f + 1.0f;
                alpha = 128 - lwsh->target[i].anm_count * 8;
            }
            SET_VECTOR(&s, k, k, k);

            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            UTL_ChangeAlpha(cp, (int) alpha);
            UTL_DrwClumpSclV(cp, &lwsh->target[i].pos, &lwsh->target[i].ang, &s, NULL);
        }
    }
    {
        Ipt *ipt;
        PLYR *plyr;
        MagMtx *mtx;
        MagVec pos;
        MagVec ang;
        MagVec tar;
        MagVec tmp3;
        MagVec sv;
        MagVec *vp;    // unused in the original as well: the debug info lists it and the stack frame has room for it
        RhSkinAnimSkin *skin;
        int i;
        float tmp;

        plyr = game->plyr;
        ang.x = ang.y = ang.z = 0.0f;

        ipt = &game->pad[plyr->no];
        tar.x = 0.0f;
        tar.y = 0.0f;
        tar.z = -0.75f;

        tmp = ipt->ax;
        tmp = -(tmp / 6.0f);
        Magvec_RotateY(&tar, &tar, tmp);

        skin = game->panm[0].skin[0];
        mtx = RwFrameGetMatrix(RhSkinFrameGetFrame(skin, 8));
        SET_VECTOR(&tmp3, 0.465582f, 0.0f, 0.0f);
        RwV3dTransformPoints(&tmp3, &tmp3, 1, mtx);
        Rwutl_LocalTransform(&pos, &tmp3);

        sv_cnt -= 0.15f;
        if (sv_cnt < 0.0f) {
            sv_cnt = 0.75f;
        }
        sv.x = 0.0f;
        sv.y = 0.0f;
        sv.z = sv_cnt;
        Magvec_RotateY(&sv, &sv, tmp);
        pos.x += sv.x;
        pos.y += sv.y;
        pos.z += sv.z;

        if (plyr->lock) {
            for (i = 0; i < 16; i++) {
                pos.x += tar.x;
                pos.y += tar.y;
                pos.z += tar.z;

                UTL_ChangeAlpha(game->ball_clump[0], 255 - i * 16);
                UTL_DrwClump(game->ball_clump[0], &pos, &ang);
            }
        }
    }

    LGT_DisableAll();
    MEM_ReturnType2();
}

/*
================
game_DispScoreParts

The points for each balloon, which rise from the place where it burst
================
*/
void game_DispScoreParts(Game *game)
{
    int i;
    SprInfo *spr;
    static char *name[10] =
            { "dummy", "p_100", "p_200", "p_300", "p_400", "p_500", "p_600", "p_700", "p_800", "p_900" };

    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *) rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *) rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *) FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *) FALSE);

    for (i = 0; i < 16; i++) {
        if (lwsh->sparts[i].active) {
            spr = Spr_GetSprInfoByName(name[lwsh->sparts[i].type]);
            if (spr) {
                spr->col.red = 255;
                spr->col.green = 255;
                spr->col.blue = 255;
                Spr_NormSpr(spr, lwsh->sparts[i].pos.x, lwsh->sparts[i].pos.y, 0.0f, 255);
            }

            lwsh->sparts[i].pos.y -= 0.5f;
            if (lwsh->sparts[i].cnt++ > 30) {
                lwsh->sparts[i].active = 0;
            }
        }
    }
}

/*
================
game_ShootingDrwTgtShadow

The shadows: balloon_shadow, which is black, drawn with a matrix that flattens it
================
*/
void game_ShootingDrwTgtShadow(Game *game)
{
    MagVec p;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    MagVec r;    // unused as well
    MagVec s;
    MagVec tmp;
    int i;
    int t;    // unused as well
    char c;    // unused as well
    float k;
    float k2;    // unused as well
    RpClump *cp;
    MagMtx sdw_mtx;
    int alpha;
    int pre_alpha;

    MEM_SetType2(47);
    LGT_DisableAll();
    LGT_Enable(game->mini_game_lgt[0]);
    Magmtx_InitMatrix(&sdw_mtx);
    sdw_mtx.up.x = -1.0f;
    sdw_mtx.up.y = 0.0f;
    sdw_mtx.up.z = 0.5f;
    cp = game->balloon_shadow;
    alpha = 255;
    k = 0.5f;
    for (i = 0; i < 16; i++) {
        if (lwsh->target[i].active) {
            pre_alpha = alpha;
            SET_VECTOR(&s, k, k, k);

            if (lwsh->target[i].anm_count == 0) {
                alpha = 128;
            } else {
                alpha = 128 - lwsh->target[i].anm_count * 8;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            if (pre_alpha != alpha) {
                UTL_ChangeAlpha(cp, alpha);
            }

            tmp = lwsh->target[i].pos;
            tmp.x -= 1.0f;
            tmp.y = 0.0f;
            tmp.z += 1.0f;
            UTL_DrwClumpSclV(cp, &tmp, &lwsh->target[i].ang, &s, &sdw_mtx);
        }
    }
    UTL_ChangeAlpha(cp, 255);
    MEM_ReturnType2();
}

/*
================
game_ShootingInitLight
================
*/
void game_ShootingInitLight(Game *game)
{
    LGT_SetDir(game->mini_game_lgt[1], -0.0f, -0.5f, -1.0f);
    LGT_SetDir(game->mini_game_lgt[2], -1.0f, -0.2f, 0.1f);

    LGT_SetColor(game->mini_game_lgt[0], 0.2f, 0.0f, 0.0f);
    LGT_SetColor(game->mini_game_lgt[1], 0.5f, 0.1f, 0.1f);

    LGT_SetColor(game->mini_game_lgt[2], 1.0f, 1.0f, 1.0f);
}

/*
================
game_ShootingMoveTgt

Moves the balloons. They bob up and down (yang) and shake after a hit (zang); from stage 4 on some move along too
================
*/
void game_ShootingMoveTgt(Game *game)
{
    int i;
    float offy;
    Shooting_Target *tar;

    for (i = 0; i < 16; i++) {
        tar = &lwsh->target[i];
        if (lwsh->target[i].active) {
            switch (lwsh->target[i].damage) {
            case 0:
                offy = 1.5f;
                break;
            case 1:
                offy = 1.75f;
                break;
            case 2:
            default:
                offy = 2.0f;
                break;
            }
            lwsh->target[i].offy2 += (offy - lwsh->target[i].offy2) * 0.9f;

            switch (lwsh->stage) {
            case 0:
            case 1:
            case 2:
            case 3:
                lwsh->target[i].pos.y = lwsh->target[i].offy + lwsh->target[i].offy2
                        + sin(DEG2RAD(lwsh->target[i].yang)) / 8.0;
                lwsh->target[i].ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                lwsh->target[i].zang *= 0.98;
                lwsh->target[i].yang += 1.0f;
                break;
            case 4:
                tar->pos.y = lwsh->target[i].offy + lwsh->target[i].offy2 + sin(DEG2RAD(lwsh->target[i].yang)) / 8.0;
                tar->ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                tar->zang *= 0.98;
                tar->yang += 1.0f;

                tar->pos.x += tar->v.x;
                if (++tar->cnt[0] > 120) {
                    tar->cnt[0] = 0;
                    tar->v.x = -tar->v.x;
                }
                break;
            case 5:
                lwsh->target[i].pos.x = cos(lwsh->target[i].ang.y * 3.14159f / 180.0f) * lwsh->target[i].r;
                lwsh->target[i].pos.z = sin(lwsh->target[i].ang.y * 3.14159f / 180.0f) * lwsh->target[i].r - 5.0;
                lwsh->target[i].ang.y += 0.25f;
                lwsh->target[i].pos.y = lwsh->target[i].offy + lwsh->target[i].offy2
                        + sin(DEG2RAD(lwsh->target[i].yang)) / 8.0;
                lwsh->target[i].ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                lwsh->target[i].zang *= 0.98;
                lwsh->target[i].yang += 1.0f;
                break;
            case 6:
                lwsh->target[i].pos.y = lwsh->target[i].offy + lwsh->target[i].offy2
                        + sin(DEG2RAD(lwsh->target[i].yang)) / 8.0;
                lwsh->target[i].ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                lwsh->target[i].zang *= 0.98;
                lwsh->target[i].yang += 1.0f;
                break;
            case 7:
                lwsh->target[i].pos.x += 0.02f;
                if (lwsh->target[i].pos.x > 9.0f) {
                    lwsh->target[i].pos.x = -9.0f;
                }
                lwsh->target[i].pos.y = lwsh->target[i].offy + lwsh->target[i].offy2
                        + sin(DEG2RAD(lwsh->target[i].yang)) / 4.0;
                lwsh->target[i].yang += 2.0f;

                lwsh->target[i].ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                lwsh->target[i].zang *= 0.98;
                break;
            case 8:
                lwsh->target[i].pos.y = lwsh->target[i].offy + lwsh->target[i].offy2
                        + sin(DEG2RAD(lwsh->target[i].yang)) / 4.0;
                lwsh->target[i].ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                lwsh->target[i].zang *= 0.98;
                lwsh->target[i].yang += 1.0f;
                break;
            case 9:
                lwsh->target[i].pos.x = cos(lwsh->target[i].ang.y * 3.14159f / 180.0f) * lwsh->target[i].r;
                lwsh->target[i].pos.z = sin(lwsh->target[i].ang.y * 3.14159f / 180.0f) * lwsh->target[i].r - 6.0;
                lwsh->target[i].ang.y += 0.25f;
                lwsh->target[i].pos.y = lwsh->target[i].offy + lwsh->target[i].offy2
                        + sin(DEG2RAD(lwsh->target[i].yang)) / 8.0;
                lwsh->target[i].ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                lwsh->target[i].zang *= 0.98;
                lwsh->target[i].yang += 1.0f;
                break;
            case 10:
                lwsh->target[i].pos.y = lwsh->target[i].offy + lwsh->target[i].offy2
                        + sin(DEG2RAD(lwsh->target[i].yang)) / 8.0;
                lwsh->target[i].ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                lwsh->target[i].zang *= 0.98;
                lwsh->target[i].yang += 1.0f;

                {
                    int ii;
                    int cnt = 0;

                    for (ii = 0; ii < 16; ii++) {
                        if (lwsh->target[ii].active) {
                            cnt++;
                        }
                    }
                    lwsh->target[i].pos.x += lwsh->target[i].v.x * (10 - cnt);
                    lwsh->target[i].pos.z += lwsh->target[i].v.z * (10 - cnt);
                }

                switch (lwsh->target[i].cnt[0]) {
                case 0:
                    if (lwsh->target[i].pos.x < -4.0f) {
                        lwsh->target[i].cnt[0]++;
                        lwsh->target[i].pos.x = -4.0f;
                        lwsh->target[i].pos.z = -9.0f;
                        lwsh->target[i].v.x = 0.0f;
                        lwsh->target[i].v.z = 0.01f;
                    }
                    // fall through
                case 1:
                    if (lwsh->target[i].pos.z > -1.0f) {
                        lwsh->target[i].cnt[0]++;
                        lwsh->target[i].pos.x = -4.0f;
                        lwsh->target[i].pos.z = -1.0f;
                        lwsh->target[i].v.x = 0.01f;
                        lwsh->target[i].v.z = 0.0f;
                    }
                    // fall through
                case 2:
                    if (lwsh->target[i].pos.x > 4.0f) {
                        lwsh->target[i].cnt[0]++;
                        lwsh->target[i].pos.x = 4.0f;
                        lwsh->target[i].pos.z = -1.0f;
                        lwsh->target[i].v.x = 0.0f;
                        lwsh->target[i].v.z = -0.01f;
                    }
                    // fall through
                case 3:
                    if (lwsh->target[i].pos.z < -9.0f) {
                        lwsh->target[i].cnt[0] = 0;
                        lwsh->target[i].pos.x = 4.0f;
                        lwsh->target[i].pos.z = -9.0f;
                        lwsh->target[i].v.x = -0.01f;
                        lwsh->target[i].v.z = 0.0f;
                    }
                    break;
                default:
                    break;
                }
                break;
            case 11:
                lwsh->target[i].pos.y = lwsh->target[i].offy + lwsh->target[i].offy2
                        + sin(DEG2RAD(lwsh->target[i].yang)) / 8.0;
                lwsh->target[i].ang.z = sin(DEG2RAD(lwsh->target[i].yang * 12.0f)) * lwsh->target[i].zang;
                lwsh->target[i].zang *= 0.98;
                lwsh->target[i].yang += 1.0f;

                lwsh->target[i].pos.x += lwsh->target[i].v.x;
                lwsh->target[i].pos.z += lwsh->target[i].v.z;
                lwsh->target[i].v.x *= 0.85;
                lwsh->target[i].v.z *= 0.85;
                break;
            }
        }
    }
}

/*
================
game_ShootingCollisionTgt

Tests the ball against the balloons. acount is the number of hits that the ball still has, -1 before the first one. Hits go
to one balloon until it bursts, and what is left to the next one it meets. After the last hit the ball is taken away
================
*/
void game_ShootingCollisionTgt(Game *game)
{
    int i;
    int j;
    float len;
    float dir_len;
    MagVec tmp;
    BALL *ball;

    ball = &game->ball;

    if (!lwsh->aflag) {
        return;
    }
    if (ball->v.z > 0.0f) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (lwsh->target[i].active) {
            len = Magvec_GetDistance(&lwsh->target[i].pos, &ball->p);
            dir_len = lwsh->target[i].scale * 1.1f;

            if (len < dir_len && !lwsh->target[i].bang) {
                lwsh->odd_ball += lwsh->add_ball;
                lwsh->add_ball = 0;

                if (lwsh->acount == -1) {
                    if (ball->shot_type == 2) {
                        lwsh->acount = 4;
                    } else if (ball->powerful) {
                        lwsh->acount = 2;
                    } else {
                        lwsh->acount = 1;
                    }
                    lwsh->dcount = 0;
                }

                for (;;) {
                    if (lwsh->acount == 0) {
                        lwsh->aflag = 0;
                        break;
                    }

                    lwsh->acount--;
                    lwsh->target[i].damage++;
                    lwsh->target[i].zang = 40.0f;

                    if (lwsh->stage == 11) {
                        lwsh->target[i].v.x = ball->v.x;
                        lwsh->target[i].v.z = ball->v.z;
                    }
                    if (lwsh->target[i].damage >= 3) {
                        lwsh->dcount++;

                        lwsh->target[i].zang = 0.0f;
                        for (j = 0; j < 16; j++) {
                            if (lwsh->target[j].active) {
                                if (j != i) {
                                    len = Magvec_GetDistance(&lwsh->target[i].pos, &lwsh->target[j].pos);
                                    if (len < 6.0f) {
                                        lwsh->target[j].zang = 5.0f;
                                    }
                                    if (len < 4.5f) {
                                        lwsh->target[j].zang = 18.0f;
                                    }
                                    if (len < 3.0f) {
                                        lwsh->target[j].zang = 30.0f;
                                    }
                                }
                            }
                        }
                        game_PlaySe(4004);
                        lwsh->target[i].bang = 1;

                        lwsh->sparts[i].active = 1;
                        lwsh->sparts[i].cnt = 0;
                        UTL_TransRWCoord(&tmp, &lwsh->target[i].pos);
                        UTL_Trans2D(&lwsh->sparts[i].pos, &tmp);
                        lwsh->sparts[i].pos.x += 320.0f;
                        lwsh->sparts[i].pos.y += 224.0f;

                        switch (lwsh->dcount) {
                        case 0:
                            break;
                        case 1:
                            lwsh->score += 100;
                            lwsh->sparts[i].type = 1;
                            break;
                        case 2:
                            lwsh->score += 200;
                            lwsh->sparts[i].type = 2;
                            break;
                        case 3:
                            lwsh->score += 400;
                            lwsh->sparts[i].type = 4;
                            break;
                        case 4:
                            lwsh->score += 800;
                            lwsh->sparts[i].type = 8;
                            break;
                        default:
                            break;
                        }

                        lwsh->target_count--;

                        if (lwsh->target_count <= 0) {
                            if (lwsh->stage == 11) {
                                lwsh->allclear = 1;
                            } else {
                                lwsh->stageclear = 1;
                            }
                        }
                        break;
                    }
                }
                if (lwsh->acount == 0) {
                    lwsh->req_count = 120;
                    lwsh->ball_wait = 1;
                }
            }
        }
    }
}

/*
================
game_ShootingDrw
================
*/
void game_ShootingDrw(Game *game)
{
    game_ShootingDrwTgt(game);
    game_ShootingDrwTgtShadow(game);
    game_DispLobster(game);

    game_DispShSprite(game);
    game_DispScoreParts(game);
}

/*
================
game_ShootingDispRankingTsk

The five best scores, and the player's own as a sixth line if it isn't one of them. work[0] is its place, or -1; that line
blinks
================
*/
void game_ShootingDispRankingTsk(Tsk *tsk)
{
    Game *game;
    static char str[16];
    static char numstr[16];
    int s;
    int i;
    int j;
    int n;
    int alpha;
    static int my_rank;
    GameMGRanking *p;
    LayObj *obj;
    LayObj *obj2;
    LayObj *parent;

    game = tsk->ptr;
    parent = Layout_GetLayObj("sr_lay0", -1);

    if (tsk->stat == -1 || tsk->stat == -2) {
        parent->disp = 0;
        TSK_DelSelf(tsk);
        return;
    }

    MEM_SetType2(47);
    if (tsk->stat == 0) {
        Layout_SetUndispGroup(game->shooting_title_gid);
        Layout_SetUndispGroup(game->shooting_game_gid);
        Layout_SetUndispGroup(game->shooting_allclear_gid);
        Layout_SetDispGroup(game->shooting_result_gid);

        Layout_UndispAll();
        Layout_SetDispLayout(parent);
        p = &game->shooting_ranking;
        strcpy(numstr, "sc_0");
        my_rank = (int) tsk->work[0];
        if (my_rank < 0) {
            n = 6;
        } else {
            Layout_GetLayObj_NN("sr_lay0", "sr_lay7", 0)->disp = 0;
            n = 5;
        }
        for (i = 0; i < n; i++) {
            if (i < 5) {
                s = MAX(0, p->score[i]);
            } else {
                s = game->mini_score;
            }
            strcpy(str, "sr_lay2");
            str[6] = '2' + i;
            obj = Layout_GetLayObj_NN("sr_lay0", str, 0);
            j = 4;

            do {
                numstr[3] = '0' + s % 10;
                obj2 = Layout_GetLayObj_PN(obj, "sc", j);
                strcpy(obj2->name, numstr);
                obj2->disp = 1;
                s /= 10;
                j--;
            } while (s > 0 && j >= 0);
        }
        tsk->stat++;
    } else {
        strcpy(str, "sr_lay2");
        if (my_rank == -1) {
            str[6] = '7';    // the line below the five
        } else {
            str[6] = '2' + my_rank;
        }
        obj = Layout_GetLayObj_NN("sr_lay0", str, 0);
        alpha = game_CalcBlink(game);
        for (j = 0; j < 7; j++) {
            Layout_GetLayObj_P(obj, j)->col.alpha = alpha;
        }
    }

    MEM_ReturnType2();
}
