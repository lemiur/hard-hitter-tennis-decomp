// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

int Memcard_SaveLoadMode = 0;

static void _MCerror(char *msg)
{
    printf("【MC】Error:%s\n", msg);
}
