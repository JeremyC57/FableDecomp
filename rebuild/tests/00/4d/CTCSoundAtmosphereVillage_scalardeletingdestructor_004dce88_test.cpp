// Behaviour test for 0x004DCE88: CTCSoundAtmosphereVillage::`scalar deleting destructor'(unsigned int) -- gives the definition back, destroys the base class, then operator delete when bit 0 is set
// No definition, one with a count of 5 and one with the last count; the other bits do not count; the object is returned.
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
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CTCSoundAtmosphere@@QAE@AAVCThing@@@Z=_Unused")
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
extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCTCSoundAtmosphereVillage@@UAEPAXI@Z")
static long g_object[8];
struct Def { void** table; long count; }; static Def g_def; static void* g_slots[3];                                     // the definition that the component holds at +0x10: the count at +4, Delete in slot 1
static void __fastcall DeleteDef(Def* self) { CHECK(self == &g_def && !self->count); Log("delete_def"); }
static void MakeDef(long count) { g_slots[0] = g_slots[2] = 0; g_slots[1] = (void*)DeleteDef; g_def.table = g_slots; g_def.count = count; }
void operator delete(void* block) { CHECK(block == g_object); Log("delete"); }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_object); Log("destroy"); }
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@Destroy@4")
int main()
{
    char* const level = Here();
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xFFFFFFFE, 0xFFFFFFFF }; static const long counts[] = { 0, 5, 1 };
    for (int i = 0; i < 6; ++i) for (int k = 0; k < 3; ++k) {
        int n; for (n = 0; n < 8; ++n) g_object[n] = 0x1110 + n; MakeDef(counts[k]); At<Def*>(g_object, 0x10) = k ? &g_def : 0; char want[60]; sprintf(want, "%sdestroy %s", k == 2 ? "delete_def " : "", flags[i] & 1 ? "delete " : "");
        CHECK((Dirty(), Function(g_object, 0, flags[i])) == g_object); EXPECT(want); CHECK(g_def.count == (k ? counts[k] - 1 : 0)); for (n = 1; n < 8; ++n) CHECK(n == 4 || g_object[n] == 0x1110 + n);
    }
    CHECK(Here() == level);
    printf(g_fails ? "004dce88_TEST FAIL\n" : "AUTO_TINY_004dce88_TEST PASS\n");
    return g_fails ? 1 : 0;
}
