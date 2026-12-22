// Calls the row 0x0046FECE on storage filled with a pattern: the three words of the empty array become 0.
#include <stdio.h>
#include <new>
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_APPEARANCE_MODIFIER_LIFETIME
#include "engine/CAppearanceModifierGraphics.h"
union Storage { void* words[3]; };
int main()
{
    Storage s = { { (void*)0xDEADBEEF, (void*)0xCAFEBABE, (void*)0x12345678 } };
    CAppearanceModifierGraphics* p = new (&s) CAppearanceModifierGraphics;
    bool ok = (void*)p == (void*)&s && s.words[0] == 0 && s.words[1] == 0 && s.words[2] == 0;
    printf(ok ? "OK_0x0046fece\n" : "FAIL\n");
    return ok ? 0 : 1;
}
