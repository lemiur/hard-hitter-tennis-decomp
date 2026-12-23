// Test data for tools/plant.c, not project source. The project's own code is in src/.

#include "common.h"

int kanji_TokenLen(char *strp)
{
    int len = 0;
    char c;

    while (1) {
        c = *strp;
        switch (c) {
        case 0:
        case 7:
        case 8:
        case 9:
        case 10:
        case 17:
        case 32:
        case 36:
        case 60:
        case 62:
            return len;
        }
        len++;
        strp += 2;
    }
}
