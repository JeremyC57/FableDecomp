// Behaviour test for 0x005B3D7A: CTCInventoryClothing::SetThingAsWearingClothingSuit(thing, suit) -- the thing takes off its clothes and puts on every part of the suit that is in the inventory
// A thing with and without the component, suits of 0 to 4 parts, parts that are there, missing or counted below 0; other holders or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, void* thing, long suit);
#pragma comment(linker, "/alternatename:@Function@16=?SetThingAsWearingClothingSuit@CTCInventoryClothing@@AAEXAAVCThing@@J@Z")
static char g_self[0x160]; static void* g_manager[2]; static void* g_table[8]; static char g_base[0x80], g_def[2][0x120]; static long g_number; static bool g_known = true;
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

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n) { memset(thing + 0x20, 0, 36); for (int i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n; }
extern "C" bool __fastcall TestBit(const unsigned long* bits, void*, unsigned int bit) { return (bits[bit >> 5] >> (bit & 31)) & 1; }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@TestBit@12")
struct Node { long Color; Node* Parent; Node* Left; Node* Right; long First; long Second; }; static Node g_nodes[5]; static char g_thing[0xC0], g_wear[4], g_other[4]; static int g_have[4];
extern "C" void* FindSuit() { ++At<long>(g_def[0], 4); return g_def[0]; }
extern "C" void __fastcall TakeOff(void* wear, void*, long kind) { CHECK(wear == g_wear && kind == 2); Log("off"); }
extern "C" void __fastcall PutOn(void* wear, void*, long item) { CHECK(wear == g_wear); char b[20]; sprintf(b, "on%ld", item); Log(b); }
extern "C" void __fastcall Upload(void* wear) { CHECK(wear == g_wear); Log("upload"); }
extern "C" long __fastcall Count(const void* self, void*, long item) { CHECK(self == g_self && item >= 70 && item < 74); return g_have[item - 70]; }
#pragma comment(linker, "/alternatename:?FindDef_CDefClassBase_GetSubDef_1@@YAPAXXZ=_FindSuit")
#pragma comment(linker, "/alternatename:?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@TakeOff@12")
#pragma comment(linker, "/alternatename:?AddAppearanceModifierWithReplace@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@PutOn@12")
#pragma comment(linker, "/alternatename:?UploadChangesToGraphics@CTCHeroAttachableAppearanceModifiers@@QAEXXZ=@Upload@4")
#pragma comment(linker, "/alternatename:?GetNumberOfItemsOfTypeInInventory@CTCInventoryBase@NInventory@@QBEJJ@Z=@Count@12")
int main()
{
    for (int k = 0; k < 5 * 81 * 4; ++k) for (int m = 0; m < 8; ++m) {
        int parts = k % 5, i, c = k / 5 % 81, base = k / 405 & 1, def = k / 405 >> 1; bool there = m & 1, near_ = (m & 2) != 0, past = (m & 4) != 0; g_number = 0x20000 + k; SetDefinitions(base, def, 5); Node* h = &g_nodes[4]; At<void*>(g_def[0], 0x28) = h; At<long>(g_def[0], 0x2C) = parts;
        for (i = 0; i < 4; ++i) { g_have[i] = c % 3 - 1; c /= 3; g_nodes[i].First = i + 1; g_nodes[i].Second = 70 + i; g_nodes[i].Color = 1; g_nodes[i].Left = 0; g_nodes[i].Right = i + 1 < parts ? &g_nodes[i + 1] : 0; g_nodes[i].Parent = i ? &g_nodes[i - 1] : h; } h->Color = 0; h->Parent = parts ? &g_nodes[0] : 0; h->Left = parts ? &g_nodes[0] : h; h->Right = parts ? &g_nodes[parts - 1] : h;
        Part p[5]; int n = 0; if (near_) { p[n].Type = 0x5A; p[n++].Object = g_other; p[n].Type = 0x5D; p[n++].Object = g_other; } if (there && !past) { p[n].Type = 0x5E; p[n++].Object = g_wear; } if (near_) { p[n].Type = 0x5F; p[n++].Object = g_other; } p[n].Type = 0; p[n].Object = past ? g_wear : g_other; SetParts(g_thing, p, n); if (there) At<unsigned long>(g_thing, 0x28) |= 0x40000000;                // past: the bit is set, the map lacks the component: the entry behind the last one is read
        char want[120]; want[0] = 0; if (there) { strcpy(want, "off "); for (i = 0; i < parts; ++i) if (g_have[i] > 0) sprintf(want + strlen(want), "on%d ", 70 + i); strcat(want, "upload "); if (!def) strcat(want, "def-gone "); if (!base) strcat(want, "base-gone "); }
        Function(g_self, 0, g_thing, g_number); EXPECT(want); CHECK(At<long>(g_base, 4) == base && At<long>(g_def[0], 4) == def);
    }
    printf(g_fails ? "005b3d7a_TEST FAIL\n" : "005b3d7a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
