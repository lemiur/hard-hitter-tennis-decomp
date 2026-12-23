// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

static Tsk tsk_buf[64];

int TSK_Exec(int type, int add_time_val)
{
    int num;
    int i;

    num = 0;
    for (i = 0; i < 64; i++) {
        if (tsk_buf[i].func && tsk_buf[i].type == type) {
            tsk_buf[i].func(&tsk_buf[i]);
            if (tsk_buf[i].timer < 0x7FFFFFFF) {
                tsk_buf[i].timer += add_time_val;
            }
            num++;
        }
    }
    return num;
}
