// utl.c -- examples for tools/rules.c: a place on the list, and one whose comment names another line

#include "common.h"

RwTexture *utl_tex[512];
static int utl_tex_num;

/*
================
UTL_ReleasePreLoadTexOne
================
*/
int UTL_ReleasePreLoadTexOne(char *name)
{
    char *s;
    int i;

    if (!name) {
        return -1;
    }
    for (i = 0; i < utl_tex_num; i++) {
        if (!utl_tex[i]) {
            continue;
        }
        s = RwTextureGetName(utl_tex[i]);
        if (s && !strcmp(name, s)) {
            Rwutl_TexDictionaryRemoveTexture(utl_tex[i]);
            if (utl_tex[i]->refCount >= 2) {    //! R17 match
                // nothing under this test in the release; 2001, line 1270: "tex(%s) refCount = %d\n", name, refCount
            }
            RwTextureDestroy(utl_tex[i]);
            utl_raster[i] = NULL;
            utl_tex[i] = NULL;
            if (i == utl_tex_num - 1) {
                while (!utl_tex[i]) {
                    if (--i < 0) {
                        break;
                    }
                }
                utl_tex_num = i + 1;
            }
            return 0;
        }
    }
    return -1;
}

/*
================
UTL_ChangeTexPtr
================
*/
void UTL_ChangeTexPtr(RpAtomic *atomic, RwTexture *old_tex, RwTexture *new_tex)
{
    RpGeometry *geo;
    RwTexture *tex;
    char *old_name;
    int i;
    int n;

    if (!old_tex) {
        return;
    }
    old_name = RwTextureGetName(old_tex);
    if (!new_tex) {    //! R17
        // nothing under this test in the release; 2001, line 1755: "---------- Tex '%s' Remove!! ------------\n", old_name
    }

    geo = atomic->geometry;
    n = geo->matList.numMaterials;
    for (i = 0; i < n; i++) {
        tex = geo->matList.materials[i]->texture;
        if (tex) {
            if (!strcmp(old_name, RwTextureGetName(tex))) {
                geo->matList.materials[i]->texture = new_tex;
                old_tex->refCount = MAX(0, old_tex->refCount - 1);
                new_tex->refCount++;
            }
        }
    }
}
