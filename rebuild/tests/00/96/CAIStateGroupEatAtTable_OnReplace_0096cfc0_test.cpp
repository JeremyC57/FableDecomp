// Behaviour test for 0x0096CFC0: CAIStateGroup_EatAtTable::OnReplace() -- the eating mode ends, the creature gets up, the seat is given back and what it holds goes: a tankard to its place, food for good
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// Leaves a value where the next call has its first local: Fable.exe reads it before it has written it.
static void __stdcall PrimeFirst(void*, void*) { } static void (__stdcall *g_prime)(void*, void*) = PrimeFirst;
struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n)
{
    static Part copies[64][24]; static int calls; static unsigned long turn; int i, k = 0, left; turn = turn * 1103515245u + 12345u; left = !n || (turn >> 24) % 2 ? -1 : (int)((turn >> 16 & 0xFF) % n); ++calls; memset(thing + 0x20, 0, 36);
    if (left >= 0) {                                    // one component has its bit, but no entry in the map: Fable.exe reads the entry behind the last one then
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; copy[k + 1].Type = copy[k + 2].Type = 0x7FFFFFFF; copy[k + 1].Object = copy[k + 2].Object = thing; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n + 2;
}

// The intelligent pointer: { table, object }. The number of living pointers is counted.
struct Pointer { void* Table; void* Item; }; static int g_pointers;
extern "C" void* __fastcall MakePointer(Pointer* self) { self->Table = 0; self->Item = 0; ++g_pointers; return self; }
extern "C" void __fastcall FreePointer(Pointer* self) { CHECK(self->Table != 0); self->Item = (void*)1; --g_pointers; }
extern "C" void __fastcall SetItem(Pointer* self, void*, void* item) { self->Item = item; }
extern "C" void* __fastcall GetItem(Pointer* self) { return self->Item; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
struct Text { const char* Chars; }; static int g_strings; static Text* g_text;      // one text lives at a time
extern "C" void* __fastcall MakeString(Text* self, void*, const char* text, long length) { CHECK(length == -1); self->Chars = text; g_text = self; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text* self) { CHECK(self == g_text); g_text = 0; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static int Add(Part* parts, int n, long type, void* object) { parts[n].Type = type; parts[n].Object = object; return n + 1; }
static char g_table[0x20], g_group[0x40], g_brain[0x40], g_creature[0x100], g_tableThing[0x100], g_other[4], g_modes[4], g_tankard[4]; static bool g_up; static long g_occupants[8];
static char g_carrying[4], g_food[0x100]; static void* g_carried; static char* g_hand;
extern "C" void* __fastcall GetPrimary(void* self) { CHECK(self == g_hand); Log("primary"); return g_carried; }
extern "C" void* __fastcall RemovePrimary(void* self, void*, bool drop) { CHECK(self == g_hand && !drop); Log("take"); return g_carried; }
extern "C" void __fastcall Kill(void* self, void*, long now) { CHECK(self == g_food && now == 1); Log("kill"); }
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@GetPrimary@4")
#pragma comment(linker, "/alternatename:?RemoveThingFromPrimarySlot@CTCCarrying@@QAEPAVCThing@@_N@Z=@RemovePrimary@12")
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
extern "C" void __fastcall SetFood(void* self, void*, long seat, void* food) { CHECK(self == g_table && seat == 5 && food == 0); Log("nofood"); }
#pragma comment(linker, "/alternatename:?SetFood@CTCTavernTable@@QAEXJPAVCThingObject@@@Z=@SetFood@16")
static bool g_state; extern "C" bool __fastcall GetSeatState(void* self, void*, long seat) { CHECK(self == g_table && seat == 5); Log("state"); return g_state; }
#pragma comment(linker, "/alternatename:?GetSeatState@CTCTavernTable@@QAE_NJ@Z=@GetSeatState@12")
extern "C" void __fastcall RemoveMode(void* self, void*, unsigned long mode) { CHECK(self == g_modes); char s[20]; sprintf(s, "mode%u", mode); Log(s); }
extern "C" bool __fastcall GetUp(void* creature, long mode, Text* name, void* brain) { CHECK(creature == g_creature && mode == 11 && !strcmp(name->Chars, "SIT_AT_TABLE_OUTOF") && brain == g_brain); Log("up"); return g_up; }
extern "C" void __fastcall FreeSeat(void* self, void*, long seat, long point) { CHECK(self == g_table && seat == 5 && point == 3 && g_occupants[5] == 105 && g_strings == 0); Log("free"); }
extern "C" void __fastcall ReplaceTankard(void* self) { CHECK(self == g_tankard); Log("tankard"); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnReplace@CAIStateGroup_EatAtTable@@MAEXXZ")
#pragma comment(linker, "/alternatename:?RemoveMode@CTCCreatureModeManager@@QAEXK@Z=@RemoveMode@12")
#pragma comment(linker, "/alternatename:?GetUpFromSitting@NCreatureMode@@YI_NAAVCThingCreatureBase@@JABVCCharString@@PAVCAIBrain@@@Z=@GetUp@16")
#pragma comment(linker, "/alternatename:?FreeSeat@CTCTavernTable@@QAEXJJ@Z=@FreeSeat@16")
#pragma comment(linker, "/alternatename:?ReplaceTankard@CTCTavernTankard@@QAEXXZ=@ReplaceTankard@4")

int main()
{
    At<void*>(g_brain, 0x18) = g_creature;
    for (int k = 0; k < 3 * 4 * 4 * 4 * 32; ++k) {
        int table = k % 3, hand = k / 3 % 4, near = k / 48 & 3, gone = k / 192 & 3, i; g_state = k / 12 & 1; g_up = (k / 24 & 1) != 0;      // table: none, a thing that is no table, a table; hand: empty, dead food, food, tankard
        memset(g_creature, 0, sizeof g_creature); memset(g_tableThing, 0, sizeof g_tableThing); memset(g_food, 0, sizeof g_food); g_food[0x91] = hand == 1 ? 3 : 6; g_carried = hand ? g_food : 0;
        Part a[10], b[4], c[4]; int n = 0; if (!(near & 2)) n = Add(a, n, 0x22, g_other); if (near & 1) n = Add(a, n, 0x30, g_other); if (gone != 1) n = Add(a, n, 0x31, g_modes); if (near & 2) n = Add(a, n, 0x34, g_other); n = Add(a, n, 0x42, g_other); if (near & 1) n = Add(a, n, 0x45, g_other); if (gone != 2) n = Add(a, n, 0x46, g_carrying); if (near & 2) n = Add(a, n, 0x47, g_other); SetParts(g_creature, a, n);
        n = 0; if (near & 1) n = Add(b, n, 0xA2, g_other); if (table == 2) n = Add(b, n, 0xB8, g_table); if (near & 2) n = Add(b, n, 0xBA, g_other); SetParts(g_tableThing, b, n);
        n = 0; if (near & 1) n = Add(c, n, 0xA2, g_other); if (hand == 3) n = Add(c, n, 0xBA, g_tankard); if (near & 2) n = Add(c, n, 0xBC, g_other); SetParts(g_food, c, n);
        for (i = 0; i < 8; ++i) g_occupants[i] = 100 + i; memset(g_table, 0x5A, sizeof g_table); At<void*>(g_table, 0x10) = g_occupants;
        memset(g_group, 0x5A, sizeof g_group); At<void*>(g_group, 4) = g_brain; At<void*>(g_group, 0x18) = table ? g_tableThing : 0; At<long>(g_group, 0x1C) = 5; At<long>(g_group, 0x20) = 3; char before[sizeof g_group]; memcpy(before, g_group, sizeof before);
        char want[200] = "mode40 "; if (table == 0) strcat(want, "mode11 "); if (table == 2) { strcat(want, g_state ? "state up free primary " : "state free primary "); if (hand >= 2) strcat(want, hand == 3 ? "take tankard " : "take kill nofood "); if (!g_state || !g_up) strcat(want, "mode11 "); }
        g_hand = gone == 2 ? g_modes : g_carrying; g_prime(gone == 1 ? g_modes : g_other, gone == 1 ? g_modes : g_other); Function(g_group);        // gone: a component that is not there leaves its pointer as it was; both pointers have the same place
 EXPECT(want); CHECK(!memcmp(before, g_group, sizeof before) && g_strings == 0); for (i = 0; i < 8; ++i) CHECK(g_occupants[i] == (table == 2 && i == 5 ? 0 : 100 + i));
    }
    printf(g_fails ? "0096cfc0_TEST FAIL\n" : "0096cfc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
