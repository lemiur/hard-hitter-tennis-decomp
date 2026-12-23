// cdrom.c -- examples for tools/rules.c: an empty branch before an else with code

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
    if (read_buf[fid] == read_buf_fixed) {    // nothing under this test in the release    //! R17
    } else {
        Mem_Free(read_buf[fid]);
    }
    read_buf[fid] = NULL;
    return 0;
}
