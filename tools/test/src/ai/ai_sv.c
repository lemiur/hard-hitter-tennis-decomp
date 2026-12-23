// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"
static float ai_pow_level[9] = {0.3f, 0.5f, 0.7f, 0.85f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
static int ai_rnd_level[9] = {100, 200, 280, 350, 450, 450, 450, 450, 450};

#define MAX(a, b) ((a) <= (b) ? (b) : (a))
#define MIN(a, b) ((a) >= (b) ? (b) : (a))

static int ai_ScoreSvPlyrStandPos(AI *ai);
static int ai_ScoreSvOppPlyrStandPos(AI *ai);
static int ai_ScoreSvPlyrShotSafety(AI *ai);

static float x_side = 4.115f - 0.7f;

#define RND(n) ((RND_Generate(0) >> 5) % (n))

int ai_AlgSvRightSlice(AI *ai)
{
    float s = 0.0f;
    float d = 0.0f;
    float conc = 0.0f;
    static int score_charatype[2][9][16] = {{{50, 20, 50, 50, 50, 50, 50, 50, 50, 50, 20, 50, 50, 50, 50, 0}, {65, 25, 55, 60, 60, 60, 60, 60, 50, 65, 25, 55, 60, 60, 60, 0}, {72, 55, 62, 60, 75, 70, 70, 70, 50, 72, 55, 62, 60, 75, 70, 0}, {62, 70, 62, 70, 70, 70, 70, 70, 50, 62, 70, 62, 70, 70, 70, 0}, {62, 70, 77, 80, 85, 90, 80, 80, 50, 62, 70, 77, 80, 85, 90, 0}, {62, 70, 77, 80, 85, 90, 80, 80, 50, 62, 70, 77, 80, 85, 90, 0}, {62, 70, 77, 80, 85, 90, 80, 80, 50, 62, 70, 77, 80, 85, 90, 0}, {62, 70, 77, 80, 85, 90, 80, 80, 50, 62, 70, 77, 80, 85, 90, 0}, {62, 70, 77, 80, 85, 90, 80, 80, 50, 62, 70, 77, 80, 85, 90, 0}}, {{55, 20, 50, 58, 58, 50, 50, 50, 50, 55, 20, 50, 58, 58, 50, 0}, {69, 20, 70, 68, 63, 62, 65, 65, 50, 69, 20, 70, 68, 63, 62, 0}, {71, 49, 80, 73, 72, 68, 75, 75, 50, 71, 49, 80, 73, 72, 68, 0}, {71, 55, 75, 80, 80, 60, 70, 70, 50, 71, 55, 75, 80, 80, 60, 0}, {71, 71, 85, 88, 91, 90, 85, 85, 50, 71, 71, 85, 88, 91, 90, 0}, {71, 71, 85, 88, 91, 90, 85, 85, 50, 71, 71, 85, 88, 91, 90, 0}, {71, 71, 85, 88, 91, 90, 85, 85, 50, 71, 71, 85, 88, 91, 90, 0}, {71, 71, 85, 88, 91, 90, 85, 85, 50, 71, 71, 85, 88, 91, 90, 0}, {71, 71, 85, 88, 91, 90, 85, 85, 50, 71, 71, 85, 88, 91, 90, 0}}};
    static int score_court[5] = {100, 30, 0, 60, 30};
    static int second_bonus[9][16] = {{-20, -20, -20, -15, -19, -20, -20, -20, -20, -20, -20, -20, -20, -20, -20, 0}, {-18, -18, -18, -13, -17, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, 0}, {-16, -16, -16, -11, -15, -16, -16, -16, -16, -16, -16, -16, -16, -16, -16, 0}, {-14, -14, -14, -9, -13, -14, -14, -14, -14, -14, -14, -14, -14, -14, -14, 0}, {-12, -12, -12, -7, -11, -12, -12, -12, -12, -12, -12, -12, -12, -12, -12, 0}, {-10, -10, -10, -5, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, 0}, {-10, -10, -10, -3, -9, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, 0}, {-10, -10, -10, -1, -7, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, 0}, {-10, -10, -10, 0, -5, -8, -10, -10, -10, -10, -10, -10, -10, -10, -10, 0}};
    static int doubles_bonus[9][16] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    if (ai->alg_no < 0) {
        ai_SetCheckParam(ai, 1, 1);
        if (ai->plyr->score->second_service) {
            s += second_bonus[ai->level][ai->plyr->chara_no];
        }
        if (ai->plyr->score->plyr_num >= 3) {
            s += doubles_bonus[ai->level][ai->plyr->chara_no];
        }
        s += ai_ScoreSvPlyrStandPos(ai) * 0.1f;
        s += ai_ScoreSvOppPlyrStandPos(ai) * 0.1f;
        conc = MIN(MAX(ai->plyr->concentration, 0.0f), 1.0f);
        if (!ai->plyr->score->second_service && !(ai->plyr->position & 1)) {
            if (!ai->plyr->save.lefty) {
                conc = 1.0f - conc;
            }
        }
        s += conc * 10.0f;
        s += ai_ScoreSvPlyrShotSafety(ai) * 0.1f;
        s += score_charatype[ai->plyr->position & 1][ai->level][ai->plyr->chara_no] * 0.3f;
        s += score_court[ai->plyr->cort->surface] * 0.1f;
        s += RND(21);
        s = MIN(MAX(s, 0.0f), 100.0f);
        return (int) s;
    }
    if (ai->time == 60) {
        ai->tossup_sw = 1;
        ai->power = ai_pow_level[ai->level];
        ai->spin = 1;
        if (ai->plyr->position & 1) {
            if (ai->plyr->save.lefty && ai->plyr->score->plyr_num >= 3 && !ai->plyr->score->second_service) {
                d = RND(ai_rnd_level[ai->level] + 1) / 100.0f;
                ai->tgt_x = d + 2.0575f;
                if (ai->tgt_x >= x_side) {
                    ai->tgt_z = 5.6f - x_side;
                    ai->tgt_x = x_side;
                    ai->tgt_x -= RND(81) / 100.0f;
                } else {
                    d = RND((int) ((9 - ai->level) / 9.0f * 100.0f) + 1) / 100.0f;
                    ai->tgt_z = d + 5.2f;
                }
            } else {
                d = RND((int) ((9 - ai->level) / 9.0f * 200.0f) + 1) / 100.0f;
                ai->tgt_x = 4.115f - d;
                d = RND((int) ((9 - ai->level) / 9.0f * 75.0f) + 1) / 100.0f;
                ai->tgt_z = 6.4f - d;
            }
        } else {
            d = RND((int) ((9 - ai->level) / 9.0f * 100.0f) + 1) / 100.0f;
            ai->tgt_x = -d;
            ai->tgt_z = 6.4f - d;
        }
    } else if (ai->plyr->stat == 4) {
        ai->chk_rec_type = -1;
        ai->alg_no = -1;
    }
    return 0;
}
