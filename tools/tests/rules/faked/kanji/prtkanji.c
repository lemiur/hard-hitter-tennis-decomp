// prtkanji.c -- examples for tools/rules.c: code dressed up as an empty branch, and inventions for what was removed

#include "common.h"

#define DBG_PRINT(x)
#define DBG_DUMP(x) ((void) 0)
#define TEST(x) if (x) { }

/*
================
MrpKwanTerm
================
*/
void MrpKwanTerm(void)
{
    MrpKwanWindow *kwin = NULL;    //! R7

    if (kwin) {    //! R17 match
        DBG_PRINT(("no window"));
    }
    if (kwin) {    //! R17 match
#ifdef DEBUG
        printf("no window");
#endif
    }
    if (kwin)
        ;    //! R17 match
    TEST(kwin);    //! R17 match
    if (kwin) {    //! R17 match
        kwin;    //! R17
    }
    if (kwin) {    //! R17 match
        (void) 0;    //! R17
    }
    if (kwin) {    //! R17 match
        DBG_DUMP(("no window"));
    }
    if (kwin) {
        int k;    //! R17 match
    }
    if (kwin) {
        { }    //! R17 match
    }
    if (kwin) {
        ;    //! R17 match
    }
    if (kwin) {
        do { } while (0);    //! R17 match
    }
    if (kwin) {    //! R17 match
        "no window";    //! R17
    }
    if (kwin) {
        kwin = NULL;
    } else {    //! R17 match
        // nothing under this test in the release
    }
}

/*
================
MrpKwanWinDestroy

The first test leaves only stack space. The call is the original's, a test of its result isn't
================
*/
void MrpKwanWinDestroy(MrpKwanWindow *kwin)
{
    if (!kwin) {
        return;
    }
    if (kwin->mode == 3) {    //! R17 match
        // nothing under this test in the release
    }
    if (kwin->string) {
        if (Mem_Free(kwin->string)) {    //! R17 match
            // nothing under this test in the release
        }
    }
}

/*
================
MrpKwan_SetMode

The original has `if (!kwin) return;`, which gives the same instructions
================
*/
void MrpKwan_SetMode(MrpKwanWindow *kwin, int mode)
{
    if (!kwin) {    //! R17 match
        // nothing under this test in the release
    } else {
        kwin->mode = mode;
    }
}
