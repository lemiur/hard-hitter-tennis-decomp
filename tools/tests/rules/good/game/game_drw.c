// game_drw.c -- examples for tools/rules.c: hardware pointers and inline assembly the original had

#include "common.h"

/*
================
game_CaptureToRaster

A pointer to a hardware register is volatile in what it points to; the pointer itself is an ordinary local
================
*/
int game_CaptureToRaster(Game *game)
{
    volatile unsigned int *s32;
    unsigned long *d64;
    int x;
    int y;
    void *img;

    s32 = (volatile unsigned int *) 0x10003000;
    img = NULL;
#ifdef DEMO
    if (game == NULL) {
#else
    if (game != NULL) {
#endif
        img = game;
    }
    d64 = img;
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            *d64++ = *s32;
        }
    }
    return 0;
}
