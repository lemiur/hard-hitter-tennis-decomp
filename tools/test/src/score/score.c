// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

int Score_AddPoint(ScoreInfo *score, int get_team)
{
    int cur_set;

    score->point[get_team]++;
    cur_set = score->set_cnt[0] + score->set_cnt[1];
    if (score->tie_break) {
        if (score->set_compo == 0) {
            score->game_cnt[cur_set][get_team] = score->point[get_team];
        }
        if (score->point[get_team] < 7 || score->point[get_team] < score->point[get_team ^ 1] + 2) {
            return 0;
        }
        if (score->set_compo) {
            score->game_cnt[cur_set][get_team]++;
        }
    } else {
        if (score->point[get_team] < 4 || score->point[get_team] < score->point[get_team ^ 1] + 2) {
            return 0;
        }
        score->game_cnt[cur_set][get_team]++;
        if (score->set_compo == 1) {
            if (score->game_cnt[cur_set][get_team] < 3) {
                return 1;
            }
        } else {
            if (score->game_cnt[cur_set][get_team] < 6 ||
                score->game_cnt[cur_set][get_team] < score->game_cnt[cur_set][get_team ^ 1] + 2) {
                return 1;
            }
        }
    }

    score->set_cnt[get_team]++;
    if (score->set_cnt[get_team] * 2 < score->total_set) {
        return 2;
    }
    return 3;
}

int Score_WhoseMatchPoint(ScoreInfo *score)
{
    int c0;
    int c1;

    c0 = score->set_cnt[0];
    c1 = score->set_cnt[1];
    if (c0 == c1) {
        if (c0 + c1 + 1 < score->total_set) {
            return -1;
        }
        return Score_WhoseSetPoint(score);
    } else if (c0 > c1) {
        if ((c0 + 1) * 2 > score->total_set && Score_WhoseSetPoint(score) == 0) {
            return 0;
        }
    } else {
        if ((c1 + 1) * 2 > score->total_set && Score_WhoseSetPoint(score) == 1) {
            return 1;
        }
    }
    return -1;
}
