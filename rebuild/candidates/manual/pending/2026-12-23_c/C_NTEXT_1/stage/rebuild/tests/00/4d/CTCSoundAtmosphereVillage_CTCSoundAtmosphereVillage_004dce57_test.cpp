// Behaviour test for 0x004DCE57: CTCSoundAtmosphereVillage::CTCSoundAtmosphereVillage(CThing&) -- the base constructor with the thing, then the class table
// The table that is written holds the deleting destructor of this class in slot 0; the two numbers of the class stay as they were.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCSoundAtmosphere@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCSoundAtmosphereVillage@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetGain@CTCSoundAtmosphereVillage@@UAEMABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCSoundAtmosphere@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCSoundAtmosphere@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCSoundAtmosphereVillage@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, void* thing);
#pragma comment(linker, "/alternatename:@Function@12=??0CTCSoundAtmosphereVillage@@QAE@AAVCThing@@@Z")
static void** g_sound[8]; static long g_thing;
struct Def { void** table; long count; }; static Def g_def; static void* g_slots[3];                                     // the definition that the component holds at +0x10: the count at +4, Delete in slot 1
static void __fastcall DeleteDef(Def* self) { CHECK(self == &g_def && !self->count); Log("delete_def"); }
static void MakeDef(long count) { g_slots[0] = g_slots[2] = 0; g_slots[1] = (void*)DeleteDef; g_def.table = g_slots; g_def.count = count; }
extern "C" void* __fastcall Base(void* self, void*, void* thing) { CHECK(self == g_sound && thing == &g_thing); g_sound[0] = 0; g_sound[1] = (void**)thing; g_sound[4] = (void**)&g_def; Log("base"); return self; }
extern "C" void __fastcall DestroyBase(void* self) { CHECK(self == g_sound); Log("destroy"); }
#pragma comment(linker, "/alternatename:??0CTCSoundAtmosphere@@QAE@AAVCThing@@@Z=@Base@12")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@DestroyBase@4")
int main()
{
    char* const level = Here();
    for (int round = 0; round < 2; ++round) {
        for (int n = 0; n < 8; ++n) g_sound[n] = (void**)(0x1110 + n); MakeDef(round ? 1 : 5);
        CHECK((Dirty(), Function(g_sound, 0, &g_thing)) == g_sound); EXPECT("base "); CHECK(g_sound[0] && g_sound[1] == (void**)&g_thing && g_sound[4] == (void**)&g_def); CHECK(g_sound[5] == (void**)0x1115 && g_sound[6] == (void**)0x1116 && g_sound[7] == (void**)0x1117);
        typedef void* (__fastcall* Slot)(void*, void*, unsigned int); CHECK(((Slot)g_sound[0][0])(g_sound, 0, 0) == g_sound); EXPECT(round ? "delete_def destroy " : "destroy "); CHECK(g_def.count == (round ? 0 : 4));
    }
    CHECK(Here() == level);
    printf(g_fails ? "004dce57_TEST FAIL\n" : "004dce57_TEST PASS\n");
    return g_fails ? 1 : 0;
}
