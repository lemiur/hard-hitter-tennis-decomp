// game_mnu.c -- examples for tools/rules.c: volatile with a note. The note is a claim, so somebody has to read it.

#include "common.h"

static volatile int court_no[10];    // volatile: written by the vertical blank handler    //! R17

struct Shared {    //! R1
    volatile int ready;    // volatile: set by the sound processor    //! R17
};

/*
================
game_DeleteFmSprite
================
*/
void game_DeleteFmSprite(Game *game)
{
    game->form_clump = NULL;
    // volatile: the display interrupt reads it
    if (*(volatile int *) &game->timer) {    //! R17
        game_EraseSprite(fm_sprdata);
    }
}
