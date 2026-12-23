// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

static char *nation_name[37] = {
    "ARG", "AUS", "AUT", "BEL", "CAN", "CHI", "CHN", "COL", "CRO", "DEN", "ESP", "FRA", "GBR", "GER", "HUN", "INA", "IND", "ITA", "JPN", "LUX", "MEX", "MON", "MOR", "NZL", "POL", "POR", "QAT", "ROM", "RUS", "SUI", "SVK", "SWE", "THA", "UAE", "USA", "UZB", "NED"
};

int game_IsMaleFaceChara(int face)
{
    switch (face) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 16:
        return 1;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
    return 0;
}

char *game_GetMenuNationName(int nno)
{
    return nation_name[nno];
}

void game_SetPtypeSprite(Game *game)
{
    int gid;

    game_SetupSprite(ptype_sprdata);
    Layout_Init();
    gid = Layout_SetData(Cdrom_GetMrgFileAdr("pt_lay.lbn"), "pt_lay0");
    Layout_SetDisp(gid);
}

void game_ReadPlWear(int no)
{
    RwTexture *tex;
    char str[128];

    sprintf(str, "we%02d", no + 1);
    tex = UTL_PreLoadTim2Tex("", str, 0, 0.0f, 1);
    Spr_SetSprite(tex->raster, str);
}
