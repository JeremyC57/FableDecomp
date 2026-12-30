// Behaviour test for 0x00706640 CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(EHeroAttachableAppearanceModifierType), linked with
// the row's own object: the list of the type becomes empty and keeps its memory, the other lists stay, bit 0 of +0x14 (Changed) is set and the frame is stamped.
#pragma comment(linker, "/alternatename:@Row@12=?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXW4EHeroAttachableAppearanceModifierType@@@Z")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@World@8")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#include <stdio.h>
#include <string.h>
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
struct SEntry { long Def; bool Rendered; char Pad[3]; };                     // CModifierEntry
struct SList { SEntry* First; SEntry* Last; SEntry* End; };
struct SLook { void* Slots; void* Thing; char Pad8[8]; long Frame; unsigned char Bits; char Pad15[0x1b]; SList* Lists; SList* ListsLast; SList* ListsEnd; char Pad3c[0xc]; };   // 0x48 bytes
static SLook g_look; static int g_worlds, g_frames; static long g_frame;
extern "C" void* __fastcall World(void* self, int) { NEED(self == &g_look && g_frames == g_worlds); ++g_worlds; return 0; }        // 0x00686A80
extern "C" long __fastcall Frame() { ++g_frames; NEED(g_frames == g_worlds); return g_frame; }                                    // 0x0049D870, a static function: it takes nothing
extern "C" void __fastcall Row(void* self, int, long type);
int main()
{
    NEED(sizeof(SLook) == 0x48);
    for (int type = 0; type < 3; ++type) for (int count = 0; count < 4; ++count) for (int bits = 0; bits < 8; ++bits) {
        static SEntry e[3][4]; SEntry before[3][4]; static SList l[3]; SList old[3]; int i, k;
        for (i = 0; i < 3; ++i) { for (k = 0; k < 4; ++k) { memset(&e[i][k], 0, sizeof(SEntry)); e[i][k].Def = 100 * i + k; e[i][k].Rendered = (k & 1) != 0; } l[i].First = e[i]; l[i].Last = e[i] + (i == type ? count : i + 1); l[i].End = e[i] + 4; }
        memset(&g_look, 0x5a, sizeof(g_look)); g_look.Bits = (unsigned char)(0xa8 | bits); g_look.Lists = l; g_look.ListsLast = g_look.ListsEnd = l + 3;
        SLook want = g_look; g_frame = 1234 + 7 * type + count; want.Frame = g_frame; want.Bits |= 1; memcpy(before, e, sizeof(e)); memcpy(old, l, sizeof(l)); old[type].Last = old[type].First;
        g_worlds = g_frames = 0; Row(&g_look, 0, type);
        NEED(memcmp(&g_look, &want, sizeof(want)) == 0); NEED(memcmp(l, old, sizeof(l)) == 0); NEED(memcmp(e, before, sizeof(e)) == 0); NEED(g_worlds == 1 && g_frames == 1);
    }
    if (g_line) { printf("FAIL line %d\n", g_line); return 1; }
    printf("00706640_TEST PASS\n"); return 0;
}
