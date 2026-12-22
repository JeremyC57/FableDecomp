// Calls the row 0x0046FEDB: a buffer is freed once, an empty array frees nothing.
#include <stdio.h>
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_APPEARANCE_MODIFIER_LIFETIME
#include "engine/CAppearanceModifierGraphics.h"
static int g_freed = 0;
static void* g_last = 0;
static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return;
    ++g_freed;
    g_last = p;
}
union Storage { void* words[3]; };
int main()
{
    int dummy = 0;
    Storage full = { { &dummy, 0, 0 } };
    Storage empty = { { 0, 0, 0 } };
    g_free_hook = 1;
    ((CAppearanceModifierGraphics*)&full)->~CAppearanceModifierGraphics();
    ((CAppearanceModifierGraphics*)&empty)->~CAppearanceModifierGraphics();
    g_free_hook = 0;
    bool ok = g_freed == 1 && g_last == &dummy;
    printf(ok ? "PASS_0046fedb\n" : "FAIL\n");
    return ok ? 0 : 1;
}
