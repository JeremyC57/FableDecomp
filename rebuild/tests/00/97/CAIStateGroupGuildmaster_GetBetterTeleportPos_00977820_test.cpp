// Behaviour test for 0x00977820: CAIStateGroup_Guildmaster::GetBetterTeleportPos(C3DVector&) -- the living teleport marker that is nearest to the enemy, nearer than the creature itself, more than
// It links the row's own object. Expected from the code of Fable.exe: the marker nearest to the enemy wins if it lives, stands nearer to the enemy than the creature does, and further away than 8; the last marker is not taken again.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* group, void* edx, float* position);
#pragma comment(linker, "/alternatename:@Function@12=?GetBetterTeleportPos@CAIStateGroup_Guildmaster@@IAE_NAAVC3DVector@@@Z")
// Pointers to things: here the pointer holds the thing itself. Temporary ones are counted, and each has to carry the right class table when it is filled.
struct Pointer { void** Table; void* Item; }; static int g_temporary; static Pointer* g_last;
extern "C" void* PointerTable[];
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void* __fastcall PointerCreated(Pointer* p) { ++g_temporary; g_last = p; p->Table = 0; p->Item = 0; return p; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCreated@4")
extern "C" void __fastcall PointerDestroyed(Pointer* p) { --g_temporary; CHECK(p == g_last); p->Item = (void*)0xDDDDDDDD; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestroyed@4")
extern "C" void* __fastcall GetPItem(const Pointer* p) { return p->Item; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
extern "C" void __fastcall SetPItem(Pointer* p, void*, void* item) { if (p == g_last && g_temporary) CHECK(p->Table == PointerTable); p->Item = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
// A thing: the bits of its components at +0x20, the sorted list of them at +0x44, the flag of the dead at +0x91.
struct Entry { long type; void* component; };
struct Thing { char Head[0x20]; unsigned long Bits[9]; Entry* First; Entry* Last; char Rest[0x400 - 0x4C]; Entry Entries[8]; };
static void Clear(Thing& thing) { memset(&thing, 0, sizeof thing); thing.First = thing.Last = thing.Entries; }
static void Add(Thing& thing, long type, void* component) { thing.Bits[type >> 5] |= 1UL << (type & 31); Entry* e = thing.Last++; for (; e > thing.First && e[-1].type > type; --e) *e = e[-1]; e->type = type; e->component = component; }
static void Kill(Thing& thing) { At<char>(&thing, 0x91) |= 1; }
static char g_group[0x3C], g_brain[0x20]; static Thing g_creature, g_enemy, g_place[4]; static Pointer g_markers[4];
extern "C" const float* __fastcall GetPos(void* thing) { return &At<float>(thing, 0x100); }                        // the test keeps the position there
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
static void Put(Thing& thing, float x, float y) { Clear(thing); At<float>(&thing, 0x100) = x; At<float>(&thing, 0x104) = y; At<float>(&thing, 0x108) = x + 1000.0f; }
struct Case { int markers; float far_away[4]; int dead; int last; float creature; int want; };                  // the distances of the markers from the enemy
int main()
{
    static const Case cases[] = {
        { 0, { 0, 0, 0, 0 }, -1, -1, 100, -1 }, { 4, { 50, 30, 20, 40 }, -1, -1, 100, 2 }, { 4, { 50, 30, 20, 40 }, 2, -1, 100, 1 }, { 4, { 50, 30, 20, 40 }, -1, 2, 100, -1 },
        { 4, { 50, 30, 20, 40 }, -1, 1, 100, 2 }, { 4, { 50, 30, 7, 40 }, -1, -1, 100, 1 }, { 4, { 50, 30, 8, 40 }, -1, -1, 100, 1 }, { 4, { 50, 30, 20, 40 }, -1, -1, 20, -1 },
        { 4, { 50, 30, 20, 40 }, -1, -1, 21, 2 }, { 1, { 9, 0, 0, 0 }, -1, -1, 100, 0 }, { 1, { 9, 0, 0, 0 }, 0, -1, 100, -1 }, { 3, { 20, 20, 20, 5 }, -1, -1, 100, 0 }, { 2, { -30, 40, 0, 0 }, -1, -1, 100, 0 } };
    for (int k = 0; k < sizeof cases / sizeof cases[0]; ++k) for (int turn = 0; turn < 2; ++turn) {
        const Case& c = cases[k]; float x = turn ? 0.6f : 1.0f, y = turn ? 0.8f : 0.0f; memset(g_group, 0, sizeof g_group); At<void*>(g_group, 4) = g_brain; At<void*>(g_brain, 0x18) = &g_creature;
        if (turn && (k == 6 || k == 7)) continue;                                             // the borders only where the numbers are exact
        Put(g_enemy, 10.0f, -5.0f); Put(g_creature, 10.0f + c.creature * x, -5.0f + c.creature * y); At<Pointer>(g_group, 0x18).Item = &g_enemy;
        for (int i = 0; i < 4; ++i) { Put(g_place[i], 10.0f + c.far_away[i] * x, -5.0f - c.far_away[i] * y); if (i == c.dead) Kill(g_place[i]); g_markers[i].Item = &g_place[i]; }
        At<Pointer*>(g_group, 0x28) = g_markers; At<Pointer*>(g_group, 0x2C) = At<Pointer*>(g_group, 0x30) = g_markers + c.markers; void* last = c.last < 0 ? 0 : &g_place[c.last]; At<Pointer>(g_group, 0x20).Item = last;
        float position[3] = { 1, 2, 3 }; bool found = Function(g_group, 0, position); CHECK(found == (c.want >= 0) && g_temporary == 0);
        CHECK(At<Pointer>(g_group, 0x20).Item == (found ? (void*)&g_place[c.want] : last));
        if (found) CHECK(memcmp(position, GetPos(&g_place[c.want]), 12) == 0); else CHECK(position[0] == 1 && position[1] == 2 && position[2] == 3);
    }
    printf(g_fails ? "00977820_TEST FAIL\n" : "00977820_TEST PASS\n");
    return g_fails ? 1 : 0;
}
