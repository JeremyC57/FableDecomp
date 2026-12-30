// Behaviour test for 0x00923510: CAIStateGroup_ServeFood::MakeFood(position, owner) -- an apple of the main player is made at the place; the owner is entered as its creator and as its owner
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
static void* g_left; extern "C" void __fastcall FreeString(Text* self) { CHECK(self == g_text); g_text = 0; --g_strings; self->Chars = (const char*)g_left; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static int Add(Part* parts, int n, long type, void* object) { parts[n].Type = type; parts[n].Object = object; return n + 1; }
static char g_group[0x60], g_world[0x20], g_defs[4], g_players[4], g_player[0x40], g_food[0x100], g_created[0x20], g_owned[4], g_other[4], g_owner[4]; static Part g_parts[2][5]; static int g_near, g_gone;        // g_gone: the component is not there, the place of the text just freed is read instead
extern "C" void* __fastcall GetWorld(void* self) { CHECK(self == g_group); Log("world"); return g_world; }
extern "C" long __fastcall GetIndex(void* self, void*, Text* name) { CHECK(self == g_defs); Log(name->Chars); return 77; }
extern "C" void* __fastcall PeekPlayers(void* self) { CHECK(self == g_group); Log("players"); return g_players; }
extern "C" void* __fastcall GetMain(void* self) { CHECK(self == g_players); Log("main"); return g_player; }
static float g_place[3];
extern "C" void* __fastcall Create(long def, float* place, long player, void* set, unsigned long flags, Text* name) { CHECK(def == 77 && place == g_place && player == 1234 && set == 0 && flags == 0 && !*name->Chars); Log("create"); return g_food; }
extern "C" void* __fastcall AddTC(void* self, void*, Text* name, bool flag, void* params)
{
    CHECK(self == g_food && !flag && params == 0 && (g_food[0x91] & 0xFF) == 0x52); Log(name->Chars); bool owned = !strcmp(name->Chars, "CTCOwnedEntity"); Part* p = g_parts[owned]; int n = 0;
    bool gone = g_gone >> owned & 1; g_left = !gone ? g_other : owned ? g_owned : g_created; n = Add(p, n, 0x22, g_other); if (g_near & 1) n = Add(p, n, 0x31, g_other); if (!gone || owned) n = Add(p, n, 0x32, g_created); if (owned && !gone) n = Add(p, n, 0x33, g_owned); if (g_near & 2) n = Add(p, n, 0x34, g_other); SetParts(g_food, p, n); return g_other;
}
extern "C" void __fastcall SetOwner(void* self, void*, void* owner) { CHECK(self == g_owned && owner == g_owner); Log("owner"); }
extern "C" void* __fastcall Function(void* self, void*, float* place, void* owner);
#pragma comment(linker, "/alternatename:@Function@16=?MakeFood@CAIStateGroup_ServeFood@@IAEPAVCThingObject@@ABVC3DVector@@PAVCThing@@@Z")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@GetIndex@12")
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CAIStateGroupBase@@IBEABVCPlayerManager@@XZ=@PeekPlayers@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@GetMain@4")
#pragma comment(linker, "/alternatename:?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z=@Create@24")
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddTC@20")
#pragma comment(linker, "/alternatename:?SetPOwner@CTCOwnedEntity@@QAEXPAVCThing@@@Z=@SetOwner@12")

int main()
{
    At<void*>(g_world, 0x10) = g_defs; At<long>(g_player, 0x28) = 1234; At<long>(g_player, 0x2C) = 1235;
    for (int k = 0; k < 1024; ++k) {
        g_near = k & 3; g_gone = k >> 2 & 3; memset(g_food, 0, sizeof g_food); g_food[0x91] = 0x50; memset(g_created, 0x5A, sizeof g_created); g_strings = 0; char want[sizeof g_created]; memcpy(want, g_created, sizeof want); At<void*>(want, 0x10) = g_owner;
        CHECK(Function(g_group, 0, g_place, g_owner) == g_food); CHECK(g_strings == 0 && g_pointers == 0 && !memcmp(want, g_created, sizeof want));
        EXPECT("world OBJECT_VILLAGE_TAVERN_APPLE players main create CTCCreatedEntity CTCOwnedEntity owner ");
    }
    printf(g_fails ? "00923510_TEST FAIL\n" : "00923510_TEST PASS\n");
    return g_fails ? 1 : 0;
}
