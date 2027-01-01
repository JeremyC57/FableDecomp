// Behaviour test for 0x00978790, on the object of this row -- CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator()
// The row's object is called through ProcessCoverThingList, its one public function, so the real sort runs. Every comparison asks two things for their
// position; the test supplies CThing::GetPos and writes down who is asked. The number of comparisons, their sequence and the final order must be those of
// Fable.exe (0x00979260, run in an emulator with the x87 unit at 53 bits, as CMainGameComponent::Update 0x00418289 sets it).
// This row: every comparison of the lists; pairs mirrored about the direction and things at the same place are decided by the rounding of the two weights.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
extern "C" void __fastcall Process(void* group, int, void** things);
#pragma comment(linker, "/alternatename:@Process@12=?ProcessCoverThingList@CAIStateGroup_CreatureAdvanceInCover@@UAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z")
struct Position { float X, Y, Z; };
struct Thing { void* unused; Position at; };
static Thing g_creature, g_target, g_things[64]; static void* g_slots[64 + 32]; static void** const g_list = g_slots + 16;
static int g_n, g_asked, g_fails, g_normalised; static unsigned long g_trace;
static unsigned long Mix(unsigned long h, int v) { return ((h ^ (unsigned long)(v & 0xff)) * 16777619UL) & 0xffffffffUL; }
static void Stop(const char* why) { printf("%s\n00978790_TEST FAIL\n", why); exit(1); }
// CThing::GetPos
extern "C" const Position* __fastcall AskPosition(Thing* thing, int)
{
    int who = thing == &g_creature ? -2 : thing == &g_target ? -1 : (int)(thing - g_things);
    if (thing != &g_creature && thing != &g_target && (thing < g_things || thing >= g_things + g_n)) Stop("the sort left the list");
    if (++g_asked > 20000) Stop("the sort does not end");
    static const int first[3] = { -2, -1, -2 };                              // creature, target, creature
    if (g_asked <= 3) { if (who != first[g_asked - 1]) Stop("wrong thing asked before the sort"); }
    else { if (who < 0) Stop("the sort asked the creature or the target"); g_trace = Mix(g_trace, who); }
    return &thing->at;
}
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@AskPosition@8")
// CBaseIntelligentPointer::GetPItem: the pointer at +4
extern "C" void* __fastcall AskItem(void** pointer, int) { return pointer[1]; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@AskItem@8")
// C2DVector::Normalise: the lists put the target two units away on an axis, so halving is exact
extern "C" float* __fastcall Halve(float* v, int) { ++g_normalised; if (v[0] * v[0] + v[1] * v[1] != 4.0f) Stop("wrong direction"); v[0] *= 0.5f; v[1] *= 0.5f; return v; }
#pragma comment(linker, "/alternatename:?Normalise@C2DVector@@QAEAAV1@XZ=@Halve@8")

static unsigned long g_seed;
static int Next() { g_seed = g_seed * 1103515245UL + 12345UL; return (int)(g_seed >> 16 & 0x7fff); }
static void Put(int i, float x, float y) { g_things[i].at.X = x; g_things[i].at.Y = y; g_things[i].at.Z = 0.0f; }
// places on a half circle that drive the sort to its depth limit
static const int g_places[48] = { 0, 20, 2, 21, 4, 22, 6, 23, 8, 24, 10, 25, 12, 26, 14, 27, 16, 28, 18, 29, 30, 31, 32, 33, 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47 };
// kind 0: anywhere, 1: pairs mirrored about the direction, 2: each place twice, 3: g_places
static void Make(int kind, int n, unsigned long seed)
{
    static const float axis[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
    g_seed = seed; float x = (float)(Next() % 512), y = (float)(Next() % 512); const float* d = axis[Next() % 4];
    memset(&g_creature, 0, sizeof g_creature); memset(&g_target, 0, sizeof g_target);
    g_creature.at.X = x; g_creature.at.Y = y; g_creature.at.Z = 7.0f; g_target.at.X = x + 2 * d[0]; g_target.at.Y = y + 2 * d[1]; g_target.at.Z = -9.0f;
    for (int i = 0; i < n;) {
        if (kind == 3) { float r = g_places[i] / 32.0f; Put(i++, x + d[0] - d[1] * r, y + d[1] + d[0] * r); continue; }
        float a = (Next() % 2560 - 1280) / 64.0f, b = (Next() % 2560 - 1280) / 64.0f; if (a == 0 && b == 0) a = 1.0f;
        Put(i++, x + d[0] * a - d[1] * b, y + d[1] * a + d[0] * b);
        if (kind == 1 && i < n) Put(i++, x + d[0] * a + d[1] * b, y + d[1] * a - d[0] * b);
        if (kind == 2 && i < n) { Put(i, g_things[i - 1].at.X, g_things[i - 1].at.Y); ++i; }
    }
    g_n = n; for (int s = 0; s < 64 + 32; ++s) g_slots[s] = 0; for (int k = 0; k < n; ++k) g_list[k] = &g_things[k];
}
// kind, length, seed, comparisons, their sequence, the final order: Fable.exe
static const struct { int kind, n, seed, compares; unsigned long trace, order; } g_want[] = {
    { 0,  0, 100,   0, 0x811c9dc5, 0x811c9dc5 },
    { 0,  1, 101,   0, 0x811c9dc5, 0x050c5d1f },
    { 0,  2, 102,   2, 0x216c306d, 0x1076963a },
    { 0,  3, 103,   4, 0x8e2991fa, 0x22ae7a28 },
    { 0,  5, 105,   9, 0x673f7d9e, 0x1ad3ae5f },
    { 0, 16, 116,  78, 0xf2aab4be, 0xb7eb74e3 },
    { 0, 17, 117,  77, 0x9cce72d3, 0x186c43e1 },
    { 0, 33, 133, 202, 0x0d960724, 0x0cfbaf37 },
    { 0, 40, 140, 278, 0xa930aebe, 0xd1de89c1 },
    { 0, 64, 164, 438, 0xbb15cdc8, 0xc86755df },
    { 1,  2, 212,   2, 0x216c306d, 0x1076963a },
    { 1,  8, 218,  23, 0xed887454, 0xec9f9aab },
    { 1, 16, 226,  76, 0x1bae0a9c, 0x8415c935 },
    { 1, 24, 234, 122, 0x3d7f4b2f, 0xabb97dcf },
    { 1, 40, 250, 275, 0x32094398, 0x5c7dd4c3 },
    { 2,  2, 222,   1, 0xeb741d64, 0xeb741d64 },
    { 2,  8, 228,  21, 0x68f1b125, 0x88fe3179 },
    { 2, 16, 236,  61, 0x0208e936, 0xd5db86b7 },
    { 2, 24, 244, 114, 0x794242af, 0xfa4611c9 },
    { 2, 40, 260, 291, 0x6a139075, 0xcd454e8f },
    { 0, 18, 1043,  72, 0xbf82f92a, 0x81471208 },
    { 3, 48,   7, 631, 0x160d5d33, 0xf203412f },
};
int main()
{
    _controlfp(_PC_53, _MCW_PC);
    for (int c = 0; c < (int)(sizeof g_want / sizeof g_want[0]); ++c) {
        Make(g_want[c].kind, g_want[c].n, g_want[c].seed);
        // the state group: its brain at +4, the brain's creature at +0x18; the pointer to the target at +0x14
        void* brain[16] = { 0 }; void* group[16] = { 0 }; void* list[3] = { g_list, g_list + g_n, g_list + g_n };
        brain[6] = &g_creature; group[1] = brain; group[6] = &g_target; g_asked = g_normalised = 0; g_trace = 2166136261UL;
        Process(group, 0, list);
        unsigned long order = 2166136261UL; bool whole = true; for (int i = 0; i < g_n; ++i) order = Mix(order, (int)((Thing*)g_list[i] - g_things));
        for (int s = 0; s < 64 + 32; ++s) if ((s < 16 || s >= 16 + g_n) && g_slots[s]) whole = false;
        int compares = (g_asked - 3) / 2;
        if (!whole || g_normalised != 1 || compares != g_want[c].compares || g_trace != g_want[c].trace || order != g_want[c].order) {
            ++g_fails; printf("list %d (kind %d, %d things): %d comparisons %08lx, order %08lx; expected %d %08lx %08lx\n", c, g_want[c].kind, g_n, compares, g_trace, order, g_want[c].compares, g_want[c].trace, g_want[c].order);
        }
    }
    printf(g_fails ? "00978790_TEST FAIL\n" : "00978790_TEST PASS\n");
    return g_fails ? 1 : 0;
}
