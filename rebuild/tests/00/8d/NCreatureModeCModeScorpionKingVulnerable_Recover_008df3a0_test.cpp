// Behaviour test for 0x008DF3A0: CModeScorpionKingVulnerable::Recover()
// It links the row's own object. Expected from the code of Fable.exe: a tail plunge at the target (+7D) is tried on the creature (+78). Taken: the combination animations of the thing (+4) are cleared and mode 37 of the creature is removed. Refused: the hit location of the belly is switched off, that of the body on.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?Recover@CModeScorpionKingVulnerable@NCreatureMode@@AAEXXZ")
struct Entry { long Type; void* Component; };
static void Use(char* thing, long type) { At<unsigned long>(thing, 0x20 + (type >> 5) * 4) |= 1ul << (type & 31); }
static void Map(char* thing, Entry* first, int count) { At<Entry*>(thing, 0x44) = first; At<Entry*>(thing, 0x48) = first + count; }
static char g_creature[0x60], g_target; static bool g_taken; static void* g_action; static const char* g_text[4]; static int g_texts;
extern "C" void* __fastcall GetPItem(void* pointer) { Say("item", pointer); return &g_target; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
extern "C" void* __fastcall MakeAction(void* action, void*, void* creature, void* target) { strcat(g_log, "plunge "); CHECK(creature == g_creature && target == &g_target); g_action = action; return action; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_ScorpionTailPlunge@@QAE@AAVCThingCreatureBase@@0@Z=@MakeAction@16")
extern "C" bool __fastcall SetAction(void* creature, void*, void* action) { strcat(g_log, "act "); CHECK(creature == g_creature && action == g_action); return g_taken; }
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=@SetAction@12")
extern "C" void __fastcall DestroyAction(void* action) { strcat(g_log, "action- "); CHECK(action == g_action); }
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=@DestroyAction@4")
extern "C" void* __fastcall GetAnimation(void* component) { Say("animation", component); return g_object + 0x300; }
#pragma comment(linker, "/alternatename:?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ=@GetAnimation@4")
extern "C" void __fastcall ClearAnims(void* p) { Say("clear", p); }
#pragma comment(linker, "/alternatename:?ClearCombinationAnims@CAnimateThing@@QAEXXZ=@ClearAnims@4")
extern "C" void __fastcall RemoveMode(void* component, void*, unsigned long mode) { Say("mode", component); CHECK(mode == 0x37); }
#pragma comment(linker, "/alternatename:?RemoveMode@CTCCreatureModeManager@@QAEXK@Z=@RemoveMode@12")
extern "C" void* __fastcall MakeString(void** string, void*, const char* text, long length) { CHECK(length == -1); *string = (void*)text; return string; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
extern "C" void __fastcall DestroyString(void*) { strcat(g_log, "string- "); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DestroyString@4")
extern "C" void* __fastcall GetLocation(void* component, void*, const char** name) { Say("locations", component); return g_object + (!strcmp(*name, "HIT_LOCATION_SCORPION_KING_BELLY") ? 0x380 : !strcmp(*name, "HIT_LOCATION_SCORPION_KING") ? 0x390 : 0); }
#pragma comment(linker, "/alternatename:?GetPHitLocationWithDefName@CTCHitLocations@@QAEPAVCHitLocation@NHitLocations@@ABVCCharString@@@Z=@GetLocation@12")
extern "C" void __fastcall SetEnabled(void* location, void*, bool on) { Say(on ? "on" : "off", location); }
#pragma comment(linker, "/alternatename:?SetEnabled@CHitLocation@NHitLocations@@QAEX_N@Z=@SetEnabled@12")
int main()
{
    g_on = true;
    static Entry parts[] = { { 0x20, 0 }, { 0x31, g_object + 0x200 }, { 0x5A, g_object + 0x210 }, { 0x7F, g_object + 0x220 } }; char* thing = g_object + 0x100;
    for (int taken = 0; taken < 2; ++taken) {
        memset(g_object, 0, sizeof g_object); memset(g_creature, 0, sizeof g_creature); g_taken = taken != 0; Use(thing, 0x5A); Map(thing, parts, 4); Use(g_creature, 0x31); Use(g_creature, 0x7F); Map(g_creature, parts, 4);
        At<void*>(g_object, 4) = thing; At<void*>(g_object, 0x78) = g_creature; Function(g_object);
        if (taken) EXPECT("item@7d plunge act action- animation@210 clear@300 mode@200 "); else EXPECT("item@7d plunge act action- locations@220 string- locations@220 string- off@380 on@390 ");
    }
    g_on = false;
    printf(g_fails ? "008df3a0_TEST FAIL\n" : "008df3a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
