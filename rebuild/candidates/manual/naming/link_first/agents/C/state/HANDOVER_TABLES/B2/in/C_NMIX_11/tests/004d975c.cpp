// Behaviour test for 0x004D975C: CTCAvoidRegionExit::CTCAvoidRegionExit(CThing& thing)
// The base gets the thing, both markers are built and get the table of their class, the next check is at frame 0; every other byte stays as it was.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCTCAvoidRegionExit@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCAvoidRegionExit@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCAvoidRegionExit@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCAvoidRegionExit@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCAvoidRegionExit@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCAvoidRegionExit@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCAvoidRegionExit@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCAvoidRegionExit@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
static char g_self[0x100]; static char* const self = g_self;
static char g_thing;
extern "C" void* __fastcall MakeBase(void* p, void* edx, void* thing) { CHECK(p == g_self && thing == &g_thing); Log("base"); return p; }
extern "C" void* __fastcall MakePointer(void* p) { CHECK(p == g_self + 0x0C || p == g_self + 0x14); CHECK(At<long>(g_self, 0) != (long)0xABABABAB); Log(p == g_self + 0x0C ? "entrance" : "exit"); At<long>(p, 0) = 7; At<long>(p, 4) = 9; return p; }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@MakeBase@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" void* __fastcall Function(void* self, void* edx, void* thing);
#pragma comment(linker, "/alternatename:@Function@12=??0CTCAvoidRegionExit@@QAE@AAVCThing@@@Z")
int main()
{
    static unsigned char want[0x100]; memset(g_self, 0xAB, 0x100); memset(want, 0xAB, 0x100); CHECK(Function(g_self, 0, &g_thing) == g_self); EXPECT("base entrance exit ");
    long table = At<long>(g_self, 0), pointer = At<long>(g_self, 0x0C); CHECK(table != 0 && pointer != 0 && pointer != 7 && pointer != table); At<long>(want, 0) = table; At<long>(want, 0x0C) = At<long>(want, 0x14) = pointer; At<long>(want, 0x10) = At<long>(want, 0x18) = 9; At<long>(want, 0x1C) = 0; CHECK(!memcmp(g_self, want, 0x100));
    printf(g_fails ? "004d975c_TEST FAIL\n" : "004d975c_TEST PASS\n");
    return g_fails ? 1 : 0;
}
