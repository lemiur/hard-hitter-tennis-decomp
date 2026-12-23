// game_mnu.c -- examples for tools/rules.c: what must agree between files, and a view with other names

#include "common.h"

struct Work {    //! R1 match, R1
    float scale;
};

typedef struct {    //! R1 match
    RwObject head;
    RwLinkList list;
} ClumpHead;    //! R1

struct Padded {    //! R1
    int used;
    char pad[12];    //! R17 match
    int _pad1;    //! R17 match
    volatile int state;    //! R17 match
};

RwInt32 Effect_stepCol;    //! R2 match, R2
int title_sprdata[4];    //! R2 match

/*
================
game_DeleteFmSprite

A local extern
================
*/
void game_DeleteFmSprite(Game *game)
{
    extern int Effect_Init;    //! R2 match

    Effect_Init = ((ClumpHead *) game->form_clump)->head.type;
}

/*
================
game_IsMaleFaceChara

An unused local that the debug info doesn't list, whatever its comment says
================
*/
int game_IsMaleFaceChara(int face)    //! R15
{
    int unused;    // unused in the original as well: the debug info lists it    //! R17 match
    static int hidden;    //! R17 match, R7

    return face;
}
