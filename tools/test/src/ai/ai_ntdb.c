// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

int ai_AlgNtDblsTarget(AI *ai)
{
    static char *alg_name = "NT_DBLS_TARGET";
    static int level_bonus[9] = { 3, 6, 9, 12, 15, 15, 15, 15, 15 };
    static int character_bonus[16] = { 20, 10, 5, 15, 10, 15, 10, 15, 10, 10, 10, 10, 10, 10, 10 };
    int sgn;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    float s;
    float d;    // unused as well
    float opp_x;
    float opp_z;

    s = 0.0f;

    if (ai->alg_no < 0) {
        if (ai->hit_p.y < 1.167f) {
            return 0;
        } else if (fabsf(ai->opp_p.z) > 7.4f && fabsf(ai->opp2_p.z) > 7.4f) {
            return 0;
        }
        s += 20.0f;

        s += level_bonus[ai->level];
        s += character_bonus[ai->plyr->chara_no];

        if (fabsf(ai->opp_p.z) <= fabsf(ai->opp2_p.z)) {
            opp_z = fabsf(ai->opp_p.z);
        } else {
            opp_z = fabsf(ai->opp2_p.z);
        }

        s += (6.4f + 1.0 - opp_z) / (6.4f + 1.0) * 20.0;
        s += (RND_Generate(0) >> 5) % 21;

        return (int) s;
    }

    if (ai->mode == 0) {
        ai->power = 1.2f;
        ai_SelectSpinType(ai);
        if (fabsf(ai->opp_p.z) <= fabsf(ai->opp2_p.z)) {
            opp_x = ai->opp_p.x;
        } else {
            opp_x = ai->opp2_p.x;
        }
        ai->tgt_z = 5.4f;
        ai->tgt_x = opp_x;
        ai->mode = 1;
    } else {
        if (ai->plyr->hit_time_valid && ai->plyr->hit_time / 15.0f < ai->power) {
            ai->power = ai->plyr->hit_time / 15.0f;
        }
        if (ai->plyr->is_turn == 0 || ai->is_move) {
            ai->chk_rec_type = -1;
            ai->alg_no = -1;
        }
    }

    return 0;
}
