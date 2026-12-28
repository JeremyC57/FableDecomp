// Behaviour test for 0x00963640: CAIStateGroup_VersusScorpionKing::IsRunnable() -- there is a living enemy of the creature group 0x80000; it is kept, with the thing at the centre of the arena, or the enemy itself when there is none, and a direction drawn by lot
// No enemy, a dead one, one without a creature definition, all groups of one bit; the search goes through lists of things of which each one lacks one property.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n)
{
    static Part copies[64][24]; static int calls; static unsigned long turn; int i, k = 0, left; turn = turn * 1103515245u + 12345u; left = !n || (turn >> 24) % 2 ? -1 : (int)((turn >> 16 & 0xFF) % n); ++calls; memset(thing + 0x20, 0, 36);
    if (left >= 0) {                                    // one component has its bit, but no entry in the map: Fable.exe reads the entry behind the last one then
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n;
}

extern "C" bool __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsRunnable@CAIStateGroup_VersusScorpionKing@@MAE_NXZ")
static char g_self[0x30], g_brain[0x20], g_creature[0xC0], g_enemy[0xC0], g_other[4], g_world[4]; static void* g_targeting[1]; static unsigned long g_seed; static bool g_none; static int g_pointers;
static void* __fastcall GetEnemy(void* t) { CHECK(t == g_targeting); Log("enemy"); return g_none ? 0 : g_enemy; }
#pragma pack(push, 1)
struct Pointer { void* Table; void* Item; };
#pragma pack(pop)
extern "C" void* __fastcall MakePointer(Pointer* p) { p->Item = 0; ++g_pointers; return p; }
extern "C" void __fastcall FreePointer(Pointer* p) { p->Item = 0; --g_pointers; }
extern "C" void __fastcall SetItem(Pointer* p, void*, void* item) { p->Item = item; }
extern "C" void* __fastcall GetItem(const Pointer* p) { return p->Item; }
extern "C" void* __fastcall GetWorld(const void* self) { CHECK(self == g_self); return g_world; }
extern "C" unsigned long* __fastcall GetSeed(const void* world) { CHECK(world == g_world); Log("seed"); return &g_seed; }
extern "C" unsigned long __fastcall Turn(unsigned long value) { return value >> 13 | value << 19; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn@4")
static void Prepare(int k, bool has, int count, unsigned long group, bool dead, bool neighbours)
{
    static void* table[32]; for (int i = 0; i < 32; ++i) table[i] = (void*)Wrong; table[29] = (void*)GetEnemy; g_targeting[0] = table; SetLookup(has, count); At<unsigned long>(g_def[0], 0xAC) = group; At<void*>(g_enemy, 0x70) = g_base[0]; g_enemy[0x91] = (char)(dead ? 0x7F : 0x7E); memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_creature;
    static Part p[3]; int n = 0; if (neighbours) { p[n].Type = 7; p[n++].Object = g_other; } p[n].Type = 8; p[n++].Object = g_targeting; if (neighbours) { p[n].Type = 9; p[n++].Object = g_other; } SetParts(g_creature, p, n); g_seed = k * 0x12345u + 77; At<void*>(g_self, 0x18) = 0; At<void*>(g_self, 0x21) = 0;
}
static bool Lucky() { unsigned long s = g_seed * 0x24A1 + 0x24DF; return (s >> 13 | s << 19) % 100 > 50; }

struct Node { Node* Next; Node* Prev; char* Thing; }; static Node g_head, g_nodes[8]; static char g_things[8][0xC0], g_tools[4];
extern "C" void* __fastcall PeekTools(const void* self) { CHECK(self == g_self); return g_tools; }
extern "C" void* __fastcall PeekList(const void* tools) { static Node* list[2]; CHECK(tools == g_tools); list[0] = &g_head; return list; }
extern "C" bool __fastcall HasName(Text** filter, void*, const char* thing) { CHECK(!strcmp((*filter)->Chars, "ARENA_CentrePoint") && ((unsigned char)thing[0x91] & 0x2D) == 0x0C); return thing[0] == 1; }
extern "C" void* __fastcall CopyString(Text** self, void*, Text** other) { return MakeString(self, 0, (*other)->Chars, -1); }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@PeekTools@4")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@PeekList@4")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z=@HasName@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
int main()
{
    static const unsigned char flags[8] = { 0x04, 0x08, 0x0D, 0x2C, 0x0C, 0xDE, 0x0C, 0x00 };          // the first four and the last are left out; 4 is another name
    int i; for (i = 0; i < 8; ++i) { g_things[i][0x91] = (char)flags[i]; g_things[i][0] = i != 4; g_nodes[i].Thing = g_things[i]; }
    for (int n = 0; n <= 8; ++n) {
        g_head.Next = n ? g_nodes : &g_head; for (i = 0; i < n; ++i) g_nodes[i].Next = i + 1 < n ? &g_nodes[i + 1] : &g_head; char* centre = n > 5 ? g_things[5] : g_enemy;
        for (int k = 0; k < 128; ++k) for (int bit = -1; bit < 32; ++bit) {
            bool has = k & 1, dead = (k & 4) != 0; int count = k >> 3 & 1; g_none = (k & 2) != 0; unsigned long group = bit < 0 ? 0 : 1ul << bit; Prepare(k + bit, has, count, group, dead, (k & 16) != 0); bool looks = !g_none && !dead, runs = looks && has && bit == 19, lucky = Lucky();
            char was[sizeof g_self]; memcpy(was, g_self, sizeof was); CHECK(Function(g_self) == runs); char want[100]; sprintf(want, "enemy %s%s", runs ? "seed " : "", looks && has && !count ? "def-gone " : ""); EXPECT(want); LOOKED(looks ? 1 : 0, count); CHECK(g_pointers == 0);
            if (runs) { At<void*>(was, 0x18) = g_enemy; was[0x1C] = lucky; At<void*>(was, 0x21) = centre; } CHECK(!memcmp(was, g_self, sizeof was));
        }
    }
    printf(g_fails ? "00963640_TEST FAIL\n" : "00963640_TEST PASS\n");
    return g_fails ? 1 : 0;
}
