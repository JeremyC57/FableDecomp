// Behaviour test for 0x004C0240: NGraphicAppearance::CTCGraphicAppearance::SetPMeshEffect(effect, for carried items, for weapons, inherited, priority, owner) -- the entry of the owner in the map, the same for what the thing carries, a new drawing
// Every combination of the three flags, weapon or not, with and without an effect and an old entry; the counts of the effects; the answer of each carried thing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, void* effect, bool items, bool weapons, bool inherited, long priority, void* owner);
#pragma comment(linker, "/alternatename:@Function@32=?SetPMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXV?$CIVCountedPointer@VCEngineMeshEffect@@@@_N11W4EAppearanceMeshEffectPriority@2@PAX@Z")
struct Entry { long type; void* component; };
static void SetMap(unsigned char* thing, Entry* entry, int count) { At<Entry*>(thing, 0x44) = entry; At<Entry*>(thing, 0x48) = entry + count; At<Entry*>(thing, 0x4C) = entry + count; memset(thing + 0x50, 0, 4); }
static void SetBit(unsigned char* thing, int type, bool on) { unsigned char mask = (unsigned char)(1 << (type & 7)); if (on) thing[0x20 + type / 8] |= mask; else thing[0x20 + type / 8] &= ~mask; }
struct Effect { void** table; long count; }; static Effect g_effect, g_old; static void* g_table[2]; static unsigned char g_thing[4][0xA0], g_appearance[4][0x60]; static long g_owner, g_carrying[3]; static struct Mesh { Effect* effect; long priority; bool items, weapons, inherited; unsigned char rest; } g_entry[4]; static int g_carried, g_large;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall Delete(Effect* self) { CHECK(self->table == g_table && self->count == 0); Log(self == &g_old ? "delete-old" : "delete"); }
static void Say(char what, int which) { char text[8]; sprintf(text, "%c%d", what, which); Log(text); }
extern "C" void __fastcall ClearEffect(unsigned char* self, void*, void* owner) { CHECK(owner == &g_owner); Say('c', (self - g_appearance[0]) / 0x60); }
extern "C" void* __fastcall Entry_(unsigned char* self, void*, void* const* owner) { int i = (self - g_appearance[0]) / 0x60; CHECK(self == g_appearance[i] + 0x0C && *owner == &g_owner); Say('e', i); return &g_entry[i]; }
extern "C" void __fastcall Carried(const void* self, void*, long** things) { CHECK(self == &g_carrying[1] && !things[0] && !things[1] && !things[2]); Log("all"); if (!g_carried) return; things[0] = (long*)malloc((g_carried + g_large) * 4); if (!things[0]) { CHECK(!"no memory"); return; } for (int i = 0; i < g_carried; ++i) things[0][i] = (long)g_thing[i + 1]; things[1] = things[2] = things[0] + g_carried; }
extern "C" void __fastcall Render(unsigned char* self) { Say('r', (self - g_thing[0]) / 0xA0); }
#pragma comment(linker, "/alternatename:?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z=@ClearEffect@12")
#pragma comment(linker, "/alternatename:??A?$map@PAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@5@@std@@QAEAAUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@ABQAX@Z=@Entry_@12")
#pragma comment(linker, "/alternatename:?GetAllCarriedThings@CTCCarrying@@QBEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z=@Carried@12")
#pragma comment(linker, "/alternatename:?AddToRenderList@CThing@@QAEXXZ=@Render@4")
int main()
{
    char* const level = Here();
    g_table[0] = (void*)Wrong; g_table[1] = (void*)Delete; Entry part[4][5];
    for (int flags = 0; flags < 64; ++flags) for (g_carried = 0; g_carried < 4; ++g_carried) for (int old = 0; old < 3; ++old) for (int carrier = 0; carrier < 2; ++carrier) {
        const bool items = flags & 1, weapons = (flags & 2) != 0, inherited = (flags & 4) != 0, weapon = (flags & 8) != 0, with = (flags & 16) != 0, plain = (flags & 32) != 0; int i; char want[200]; want[0] = 0; g_effect.table = g_old.table = g_table; const int base = old || g_carried == 1 ? 10 : 0; g_effect.count = base; g_old.count = old == 1 ? 1 : 50;
        for (i = 0; i < 4; ++i) { memset(g_thing[i], (flags * 5 + g_carried + old + (flags >> 3)) & 1 ? 0xFF : 0, 0xA0); memset(g_appearance[i], 0x5A, 0x60); At<void*>(g_appearance[i], 4) = g_thing[i]; g_appearance[i][0x58] = 1; SetBit(g_thing[i], 0x48, i ? (i == 2) != plain : weapon); SetBit(g_thing[i], 0x5B, i != 3 || plain); SetBit(g_thing[i], 0x46, !i && carrier);
            static const long types[] = { 0x45, 0x46, 0x47, 0x5A, 0x5B }; for (int p = 0; p < 5; ++p) { part[i][p].type = types[p]; part[i][p].component = p < 3 ? (void*)&g_carrying[p] : p == 4 ? (void*)g_appearance[i] : (void*)0; } SetMap(g_thing[i], part[i], 5); memset(&g_entry[i], 0x5A, sizeof(Mesh)); g_entry[i].effect = old == 1 && i ? 0 : old ? &g_old : 0; if (old == 2 && !i) g_entry[i].effect = &g_effect; }
        int kept = 0; bool first = true; for (i = 0; i < 4; ++i) { const bool is_weapon = i ? (i == 2) != plain : weapon; if (i && (!items || !carrier || i > g_carried || (!weapons && is_weapon) || (i == 3 && !plain))) continue;
            if (i && first) { strcat(want, "all "); first = false; } if (weapons || !is_weapon) { if (!with) sprintf(want + strlen(want), "c%d ", i); sprintf(want + strlen(want), "e%d ", i); if (!i && old == 1) strcat(want, "delete-old "); ++kept; } if (i) sprintf(want + strlen(want), "r%d ", i); }
        if (first && items && carrier) strcat(want, "all "); strcat(want, "r0 "); if (with) ++g_effect.count;
        Dirty(); Function(g_appearance[0], 0, with ? &g_effect : 0, items, weapons, inherited, 3, &g_owner); if (with && base + kept == 0) strcat(want, "delete "); EXPECT(want); int held = base; for (i = 0; i < 4; ++i) { const bool is_weapon = i ? (i == 2) != plain : weapon, reached = !i || (items && carrier && i <= g_carried && (weapons || !is_weapon) && (i != 3 || plain)), set = reached && (weapons || !is_weapon);
            if (set) CHECK(g_entry[i].effect == (with ? &g_effect : 0) && g_entry[i].priority == 3 && g_entry[i].items == items && g_entry[i].weapons == weapons && g_entry[i].inherited == (i ? true : inherited)); else CHECK(g_entry[i].priority == 0x5A5A5A5A); if (set && with && !(old == 2 && !i)) ++held; if (set && !with && old == 2 && !i) --held; CHECK(g_appearance[i][0x58] == (reached ? 5 : 1)); }
        CHECK(g_effect.count == held);
    }
    g_carried = 1; g_large = 0x200000; At<void*>(g_appearance[0], 4) = g_thing[0]; for (int round = 0; round < 600 && !g_fails; ++round) { g_effect.count = 100000; SetBit(g_thing[0], 0x46, true); (Dirty(), Function(g_appearance[0], 0, &g_effect, true, true, false, 1, &g_owner)); g_log[0] = 0; }      // the list of 8 MB is given back each time
    CHECK(Here() == level);
    printf(g_fails ? "004c0240_TEST FAIL\n" : "004c0240_TEST PASS\n");
    return g_fails ? 1 : 0;
}
