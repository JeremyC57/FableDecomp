// Behaviour test for 0x009239C0: CAIStateGroup_ServeFood::OnReplace() -- the serving point is given up, food in the hand is taken away, the table and the seat are forgotten
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n)
{
    static Part copies[64][24]; static int calls; static unsigned long turn; int i, k = 0, left; turn = turn * 1103515245u + 12345u; left = !n || (turn >> 24) % 2 ? -1 : (int)((turn >> 16 & 0xFF) % n); ++calls; memset(thing + 0x20, 0, 36);
    if (left >= 0) {                                    // one component has its bit, but no entry in the map: Fable.exe reads the entry behind the last one then
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; copy[k + 1].Type = copy[k + 2].Type = 0x7FFFFFFF; copy[k + 1].Object = copy[k + 2].Object = thing; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n + 2;
}

static int Add(Part* parts, int n, long type, void* object) { parts[n].Type = type; parts[n].Object = object; return n + 1; }
static char g_table[0x20], g_group[0x60], g_brain[0x40], g_creature[0x100], g_tableThing[0x100], g_other[4];
static char g_carrying[4], g_food[0x100]; static void* g_carried; static void* g_stale; static char* g_at;
extern "C" void* __fastcall GetPrimary(void* self) { CHECK((self == g_carrying || self == g_stale)); Log("primary"); return g_carried; }
extern "C" void* __fastcall RemovePrimary(void* self, void*, bool drop) { CHECK((self == g_carrying || self == g_stale) && !drop); Log("take"); return g_carried; }
extern "C" void __fastcall Kill(void* self, void*, long now) { CHECK(self == g_food && now == 1); Log("kill"); }
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@GetPrimary@4")
#pragma comment(linker, "/alternatename:?RemoveThingFromPrimarySlot@CTCCarrying@@QAEPAVCThing@@_N@Z=@RemovePrimary@12")
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
extern "C" void __fastcall SetFood(void* self, void*, long seat, void* food) { CHECK(self == g_at && seat == 5 && food == 0); Log("nofood"); }
#pragma comment(linker, "/alternatename:?SetFood@CTCTavernTable@@QAEXJPAVCThingObject@@@Z=@SetFood@16")
extern "C" void __fastcall FreePoint(void* self, void*, long point) { CHECK(self == g_at && point == 9 && g_table[0xC] == 1); Log("point"); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnReplace@CAIStateGroup_ServeFood@@MAEXXZ")
#pragma comment(linker, "/alternatename:?FreeServingPoint@CTCTavernTable@@QAEXJ@Z=@FreePoint@12")

int main()
{
    At<void*>(g_brain, 0x18) = g_creature;
    for (int k = 0; k < 1024; ++k) {
        int hand = k % 4; bool table = hand != 3; int gone = k >> 4 & 3; bool below = (k & 4) != 0, above = (k & 8) != 0; if (!table) hand = 2;      // hand: empty, dead food, living food
        memset(g_creature, 0, sizeof g_creature); memset(g_tableThing, 0, sizeof g_tableThing); memset(g_food, 0xFE, sizeof g_food); g_food[0x91] = hand == 1 ? 3 : 6; g_carried = hand ? g_food : 0;
        Part a[4], b[4]; int n = 0; if (k & 64) n = Add(a, n, 0x42, g_other); if (below) n = Add(a, n, 0x45, g_other); if (gone != 2) n = Add(a, n, 0x46, g_carrying); if (above) n = Add(a, n, 0x47, g_other); SetParts(g_creature, a, n);
        n = 0; if (k & 64) n = Add(b, n, 0xA2, g_other); if (below) n = Add(b, n, 0xB7, g_other); if (gone != 1) n = Add(b, n, 0xB8, g_table); if (above) n = Add(b, n, 0xB9, g_other); SetParts(g_tableThing, b, n);
        memset(g_table, 1, sizeof g_table); memset(g_group, 0x5A, sizeof g_group); At<void*>(g_group, 4) = g_brain; At<void*>(g_group, 0x18) = table ? g_tableThing : 0; At<long>(g_group, 0x1C) = 5; At<long>(g_group, 0x44) = 9;
        char want[sizeof g_group], wantTable[sizeof g_table]; memcpy(want, g_group, sizeof want); memcpy(wantTable, g_table, sizeof wantTable); if (table) { At<long>(want, 0x18) = 0; At<long>(want, 0x1C) = At<long>(want, 0x44) = -1; wantTable[0xC] = 0; }
        g_stale = gone == 2 ? (void*)0xB8 : 0; g_at = gone == 1 ? g_group : g_table; if (table && gone == 1) { want[0xC] = 0; wantTable[0xC] = 1; } Function(g_group);        // gone: the pointer of a component that is not there keeps what its place holds, first the group itself, then the last number that was looked for
 EXPECT(!table ? "" : hand == 2 ? "point primary take kill nofood " : "point primary "); CHECK(!memcmp(want, g_group, sizeof want) && !memcmp(wantTable, g_table, sizeof wantTable));
    }
    printf(g_fails ? "009239c0_TEST FAIL\n" : "009239c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
