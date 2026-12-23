// layout.c -- examples for tools/rules.c: two files each with their own LOCALWORK, but this isn't the original's

#include "common.h"

typedef struct {
    int lbn_num;                                    // 0x0
    int disp[12];                                   // 0x4
    char data[12][6144];                            // 0x34
    int obj_num;                                    // 0x12034
    LayObj obj[640];                                // 0x12038
    u_short index[640];                               // 0x23838
} LOCALWORK;    //! R1 match
//    // 0x23D38 bytes

static LOCALWORK localwork;
