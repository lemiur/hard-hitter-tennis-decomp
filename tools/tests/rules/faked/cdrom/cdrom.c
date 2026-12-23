// cdrom.c -- examples for tools/rules.c: a comment outside the braces, and an assignment dressed up as a test

#include "common.h"

static void *read_buf[3] = { NULL };
static void *read_buf_fixed = NULL;
static void *mrg_read_ptr;

/*
================
Cdrom_Fclose
================
*/
int Cdrom_Fclose(void *fptr)
{
    int fid;

    fid = (int) fptr - 1;
    if (fid == 32766) {
        return 0;
    }
    if (fid >= 28672) {
        mrg_read_ptr = NULL;
        return 0;
    }
    if (fid >= 3) {
        return sceClose(fid - 3);
    }
    // nothing under this test in the release
    if (read_buf[fid] == read_buf_fixed) {    //! R17 match
        // the original does nothing here
    } else {    // nothing under this test in the release
        Mem_Free(read_buf[fid]);
    }
    if ((read_buf[fid] = NULL)) {    //! R17 match
        // nothing under this test in the release
    }
    return 0;
}
