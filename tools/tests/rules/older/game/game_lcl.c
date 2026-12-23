// game_lcl.c -- examples for tools/rules.c: code that can't be reached, on the list

#include "common.h"

/*
================
game_ManipulateDbgLight
================
*/
void game_ManipulateDbgLight(Game *game)
{
    return;

    if (IPT_dbg_pad2->btn & 0x40) {    //! R17
        MagVec v;    //! R7
        MagVec yv;    //! R7
        MagVec rv;    //! R7
        MagCol *col_p;    //! R7
        MagMtx mtx;    //! R7
        unsigned char *p8;    //! R7

        col_p = &game->court_lgt[game->dbg_csr1]->col;
        if (game->dbg_csr2 == 0) {
            p8 = &col_p->red;
        } else if (game->dbg_csr2 == 1) {
            p8 = &col_p->green;
        } else {
            p8 = &col_p->blue;
        }
        if (IPT_dbg_pad2->btn & 0x1000) {
            *p8 = MAX(0, *p8 - 2);
        } else if (IPT_dbg_pad2->btn & 0x4000) {
            *p8 = MIN(255, *p8 + 2);
        }
        LGT_ReflectColor(game->court_lgt[game->dbg_csr1]);
        if (IPT_dbg_pad2->btn_r & 0x8000) {
            game->dbg_csr2 = MAX(0, game->dbg_csr2 - 1);
        } else if (IPT_dbg_pad2->btn_r & 0x2000) {
            game->dbg_csr2 = MIN(2, game->dbg_csr2 + 1);
        }
        if (game->dbg_csr1 > 0) {    // 0 is the ambient light, which has no direction
            if (IPT_dbg_pad2->btn & 0xF0000) {
                v = game->court_lgt[game->dbg_csr1]->v;
                if (IPT_dbg_pad2->btn & 0x40000) {
                    Magvec_RotateY(&v, &v, 4.0f);
                } else if (IPT_dbg_pad2->btn & 0x80000) {
                    Magvec_RotateY(&v, &v, -4.0f);
                }
                if (IPT_dbg_pad2->btn & 0x30000) {
                    SET_VECTOR(&yv, 0.0f, 1.0f, 0.0f);
                    RwV3dCrossProduct(&rv, &yv, &v);
                    Magmtx_InitMatrix(&mtx);
                    if (IPT_dbg_pad2->btn & 0x10000) {
                        Magmtx_Rotate(&mtx, &rv, 4.0f);
                    } else {
                        Magmtx_Rotate(&mtx, &rv, -4.0f);
                    }
                    Magmtx_Transform(&mtx, &v, &v);
                }
                LGT_SetDirPos(game->court_lgt[game->dbg_csr1], &v, NULL);
                game->court_lgt[game->dbg_csr1]->v = v;
            }
        }
        if (IPT_dbg_pad2->btn_e & 0x80) {
            game_SetLightTestParam(game, game->court_lgt);
        }
    } else {
        if (IPT_dbg_pad2->btn_r & 0x1000) {
            game->dbg_csr1 = MAX(0, game->dbg_csr1 - 1);
        } else if (IPT_dbg_pad2->btn_r & 0x4000) {
            game->dbg_csr1 = MIN(4, game->dbg_csr1 + 1);
        }
        if (IPT_dbg_pad2->btn_r & 0x8000) {
            game->dbg_csr2 = MAX(0, game->dbg_csr2 - 1);
        } else if (IPT_dbg_pad2->btn_r & 0x2000) {
            game->dbg_csr2 = MIN(2, game->dbg_csr2 + 1);
        }
    }
}
