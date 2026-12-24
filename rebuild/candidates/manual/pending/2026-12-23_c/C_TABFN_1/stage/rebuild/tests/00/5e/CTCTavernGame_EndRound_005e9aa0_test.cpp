// Behaviour test for 0x005E9AA0: links the row object and calls CTCTavernGame::EndRound(). GameInSession (+0x29) is cleared; no other byte of the object changes.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/CTCTavernGame.h"

static char g_storage[sizeof(CTCTavernGame)];
int main(void)
{
    unsigned i;
    memset(g_storage, 1, sizeof g_storage);
    ((CTCTavernGame*)g_storage)->CTCTavernGame::EndRound();
    for (i = 0; i < sizeof g_storage; ++i)
        if (g_storage[i] != (i == 0x29 ? 0 : 1)) { printf("005e9aa0_TEST FAIL at +0x%x\n", i); return 1; }
    printf("OK_005e9aa0\n");
    return 0;
}
