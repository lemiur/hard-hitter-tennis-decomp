// game_mnu.c -- examples for tools/rules.c: genuine code. Nothing here may be reported.

#include "common.h"

static int player_chnum[17];
static int court_no[10];
static char *sname[28] = {
    "asm volatile", "/* not a comment", "// nor this", "do { } while (0);", "a \" b",
};

GameMenuSpriteData title_sprdata[4];

/*
================
game_strlower

Probes nothing: the words probe and fake may appear in a comment. "// fake shadow" is a kind of shadow.
================
*/
void game_strlower(char *dest, char *sou)
{
    int ans;

    ans = sprintf(dest, "%s", sou);
    // probe the string for its end
    while (*sou) {
        *dest++ = *sou++;
        ans++;
    }
    // fake shadow under the ball
    *dest = '\0';
}

/*
================
game_SetPtypeSprite

R36: the original assigns gid twice
================
*/
void game_SetPtypeSprite(Game *game)
{
    int gid;

    gid = player_chnum[0];
    gid = court_no[1];
    if (sname[gid] == NULL) {
        game->form_clump = NULL;
    }
}
