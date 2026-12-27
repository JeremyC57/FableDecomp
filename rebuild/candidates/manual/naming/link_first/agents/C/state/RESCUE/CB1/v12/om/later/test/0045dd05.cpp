// Behaviour test for 0x0045DD05, the assignment of COpinionReactionMaskDef, linked with the row's object: the base is assigned first, then the flag at +0x39 is copied and the
// tree at +0x3C is assigned from the tree of the other definition; nothing else is written. Both callees are the test's own.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_steps = 0;
static struct { char what; const void* on; const void* from; unsigned char flag; } g_log[8];
static unsigned char g_to[0x50], g_from[0x50];
static void Log(char what, const void* on, const void* from) { if (g_steps < 8) { g_log[g_steps].what = what; g_log[g_steps].on = on; g_log[g_steps].from = from; g_log[g_steps].flag = g_to[0x39]; } ++g_steps; }

extern "C" void* __fastcall BaseAssign(void* self, void*, const void* other) { Log('b', self, other); return self; }
extern "C" void* __fastcall TreeAssign(void* self, void*, const void* other) { Log('t', self, other); return self; }
#pragma comment(linker, "/alternatename:??4CParentDefClassBase@@QAEAAV0@ABV0@@Z=@BaseAssign@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAEAAV01@ABV01@@Z=@TreeAssign@12")

extern "C" void* __fastcall Assign(void* self, void*, const void* other);
#pragma comment(linker, "/alternatename:@Assign@12=??4COpinionReactionMaskDef@@QAEAAV0@ABV0@@Z")

static int Fail(const char* what) { printf("FAIL %s\n", what); return 1; }

int main()
{
    static unsigned char expected[0x50], from[0x50];
    for (int flag = 0; flag < 2; ++flag) {
        memset(g_to, 0x5a, sizeof g_to); memset(g_from, 0xa5, sizeof g_from); g_from[0x39] = (unsigned char)flag;
        memcpy(expected, g_to, sizeof g_to); expected[0x39] = (unsigned char)flag; memcpy(from, g_from, sizeof g_from);
        g_steps = 0;
        if (Assign(g_to, 0, g_from) != g_to) return Fail("result");
        if (g_steps != 2 || g_log[0].what != 'b' || g_log[1].what != 't') return Fail("order of the calls");
        if (g_log[0].on != g_to || g_log[0].from != g_from) return Fail("arguments of the base assignment");
        if (g_log[0].flag != 0x5a) return Fail("the flag is written before the base is assigned");
        if (g_log[1].on != g_to + 0x3c || g_log[1].from != g_from + 0x3c) return Fail("arguments of the tree assignment");
        if (memcmp(g_to, expected, sizeof g_to) != 0) return Fail("the object written to");
        if (memcmp(g_from, from, sizeof g_from) != 0) return Fail("the other object changed");
    }
    printf("0045dd05_TEST PASS\n");
    return 0;
}
