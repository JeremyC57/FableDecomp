// Behaviour test for 0x005B5BE6: CTCInventoryClothing::OnItemHighlighted(item) -- the mannequin shows the suit or the piece of clothing under the cursor
// Open or closed, with and without a mannequin, a suit, a piece with and without a place, no item; other holders or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, long item);
#pragma comment(linker, "/alternatename:@Function@12=?OnItemHighlighted@CTCInventoryClothing@@UAEXJ@Z")
static char g_self[0x170]; static void* g_manager[2]; static void* g_table[8]; static char g_base[0x80], g_def[2][0x120]; static long g_number; static bool g_known = true;
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall Delete(void* d) { Log(d == g_base ? "base-gone" : d == g_def[0] ? "def-gone" : "def2-gone"); }
static void SetDefinitions(long base, long def, long def2)            // what others hold of the three definitions; 0 = the row's own handle is the last
{
    for (int i = 0; i < 8; ++i) g_table[i] = (void*)Wrong; g_table[1] = (void*)Delete; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def);
    At<void*>(g_base, 0) = At<void*>(g_def[0], 0) = At<void*>(g_def[1], 0) = g_table; At<long>(g_base, 4) = base; At<long>(g_def[0], 4) = def; At<long>(g_def[1], 4) = def2;
}
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_known ? g_base : 0; if (g_known) ++At<long>(g_base, 4); return result; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
static char g_mannequin[4]; static long g_part, g_slot; static bool g_suit;
extern "C" long FindSuit(const void*, long) { if (!g_suit) return 0; ++At<long>(g_def[0], 4); return (long)g_def[0]; }
extern "C" long FindModifier(const void*, long) { ++At<long>(g_def[1], 4); return (long)g_def[1]; }
extern "C" void NoRelease(void*) { Wrong(0); }
extern "C" void __fastcall BaseHighlighted(void* self, void*, long item) { CHECK(self == g_self && item == g_number); Log("base"); }
extern "C" void __fastcall WearSuit(void* self, void*, void* thing, long suit) { CHECK(self == g_self && thing == g_mannequin && suit == g_number); Log("suit"); }
extern "C" void __fastcall WearSelected(void* self, void*, void* thing) { CHECK(self == g_self && thing == g_mannequin); Log("wear"); }
extern "C" void __fastcall SetUp(void* self) { CHECK(self == g_self); Log("setup"); }
extern "C" long* __fastcall AtPart(void* map, void*, const long* part) { CHECK(map == g_self + 0x140 && *part == g_part); Log("choose"); return &g_slot; }
#pragma comment(linker, "/alternatename:?TmplSink_s7_0@@YAJPBXJ@Z=_FindSuit")
#pragma comment(linker, "/alternatename:?TmplSink_s7_1@@YAJPBXJ@Z=_FindModifier")
#pragma comment(linker, "/alternatename:?ReleaseDef_s7@@YAXPAX@Z=_NoRelease")
#pragma comment(linker, "/alternatename:?OnItemHighlighted@CTCInventoryBase@NInventory@@UAEXJ@Z=@BaseHighlighted@12")
#pragma comment(linker, "/alternatename:?SetThingAsWearingClothingSuit@CTCInventoryClothing@@AAEXAAVCThing@@J@Z=@WearSuit@16")
#pragma comment(linker, "/alternatename:?SetThingAsWearingSelectedClothes@CTCInventoryClothing@@AAEXAAVCThing@@@Z=@WearSelected@12")
#pragma comment(linker, "/alternatename:?SetUpSelectedClothes@CTCInventoryClothing@@AAEXXZ=@SetUp@4")
#pragma comment(linker, "/alternatename:??A?$map@W4EClothingSuitPart@@JU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@QAEAAJABW4EClothingSuitPart@@@Z=@AtPart@12")
int main()
{
    static const long items[] = { -5, 0, 1, 0x30001 };
    for (int k = 0; k < 1024; ++k) {
        #define F(n) (((k >> (n)) & 1) != 0)
        bool open = F(0), mannequin = F(1), use = F(2); g_suit = F(3); int base = k >> 4 & 1, def = k >> 5 & 1, def2 = k >> 6 & 1; g_part = F(7) ? 4 : 0; g_number = items[k >> 8 & 3]; SetDefinitions(base, def, def2); At<long>(g_def[1], 0x4C) = g_part; g_slot = -9; memset(g_self, 0x5A, sizeof g_self); g_self[0x58] = open; At<void*>(g_self, 0x158) = mannequin ? g_mannequin : 0; g_self[0x15C] = use; char before[sizeof g_self]; memcpy(before, g_self, sizeof before);
        char want[120]; want[0] = 0; bool runs = open && mannequin, asks = runs && g_number > 0; if (open) strcpy(want, "base "); if (asks && g_suit) { if (use) strcat(want, "suit "); if (!def) strcat(want, "def-gone "); } else if (runs) { strcat(want, "setup "); if (asks && g_part) strcat(want, "choose "); if (use) strcat(want, "wear "); if (asks && !def2) strcat(want, "def2-gone "); } if (asks && !base) strcat(want, "base-gone ");
        Function(g_self, 0, g_number); EXPECT(want); CHECK(g_slot == (asks && !g_suit && g_part ? g_number : -9) && !memcmp(before, g_self, sizeof before) && At<long>(g_base, 4) == base && At<long>(g_def[0], 4) == def && At<long>(g_def[1], 4) == def2);
    }
    printf(g_fails ? "005b5be6_TEST FAIL\n" : "005b5be6_TEST PASS\n");
    return g_fails ? 1 : 0;
}
