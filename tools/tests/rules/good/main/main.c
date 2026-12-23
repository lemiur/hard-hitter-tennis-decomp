// main.c -- examples for tools/rules.c: hardware registers and addresses. Nothing here may be reported.

#include "common.h"

static void main_ExitAll(void);

static int main_fps;

#define GIF_STAT (*(volatile u_int *) 0x10003020)

/*
================
main_ExitAll
================
*/
static void main_ExitAll(void)
{
    int n;
    int err;

    err = (int) fabsf(sinf(1.0f)) + LANG_Get();
    for (n = 0; n < 4; n++) {
        err |= n;
    }
    main_fps = err;
}

/*
================
MAIN_WaitVSync
================
*/
void MAIN_WaitVSync(int cnt)
{
    unsigned int s;

    s = cnt;
    while (s--) {
    }
    *(volatile u_int *) 0x10003000 = 1;
    while (GIF_STAT & 0x1F000000) {
    }
    while (*(volatile u_int *) (0x10003000 + 0x20) & 1);
    main_ExitAll();
}
