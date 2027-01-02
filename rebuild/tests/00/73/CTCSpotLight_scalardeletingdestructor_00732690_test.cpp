// Behaviour test of 0x00732690, the scalar deleting destructor of CTCSpotLight, run on the object of 0x00731D40, which writes it together with the class table.
// The destructor and operator delete are stand-ins. The function calls the destructor once with its object, then frees the object only if bit 0 of the flag is set, and returns the object.
#include <stdio.h>
#include <stdlib.h>
static int g_step, g_ended, g_freed; static void* g_endedWhat; static void* g_freedWhat;
void __cdecl operator delete(void* p) { g_freed = ++g_step; g_freedWhat = p; }
extern "C" void __fastcall EndObject(void* self) { g_ended = ++g_step; g_endedWhat = self; }
extern "C" void* __fastcall Subject(void* self, unsigned long, unsigned int flags);
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xfffffffe, 0xffffffff, 0x100, 0x101 }; static char object[64]; int fails = 0;
    for (int i = 0; i < 8; ++i) {
        for (int k = 0; k < 64; ++k) object[k] = (char)(k + 1);
        g_step = g_ended = g_freed = 0; g_endedWhat = g_freedWhat = 0; void* self = object + 16;
        if (Subject(self, 0, flags[i]) != self) { ++fails; printf("flags %x: another result\n", flags[i]); }
        if (g_ended != 1 || g_endedWhat != self) { ++fails; printf("flags %x: the destructor is not the first call, or has another object\n", flags[i]); }
        if (flags[i] & 1 ? g_freed != 2 || g_freedWhat != self || g_step != 2 : g_step != 1) { ++fails; printf("flags %x: freed %d, %d calls\n", flags[i], g_freed, g_step); }
        for (int k = 0; k < 64; ++k) if (object[k] != (char)(k + 1)) { ++fails; printf("flags %x: byte %d is written\n", flags[i], k); break; }
    }
    printf(fails ? "FAIL\n" : "PASS_00732690\n"); return fails != 0;
}
#pragma comment(linker, "/alternatename:@Subject@12=??_GCTCSpotLight@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CTCSpotLight@@UAE@XZ=@EndObject@4")
// The other names belong to functions of that file which this test does not call.
extern "C" void __cdecl Outside() { printf("a function outside the test was called\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Outside")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?EditorDrawPreparePrimitivesForRendering@CTCSpotLight@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCSpotLight@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCSpotLight@@UBE?AVCCharString@@XZ=_Outside")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCSpotLight@@UBE?AW4ETCInterfaceType@@XZ=_Outside")
#pragma comment(linker, "/alternatename:?GetMeshesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetTexturesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCSpotLight@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsAppearanceSentEveryRenderFrame@CAGraphicAppearanceComponent@NGraphicAppearance@@UAE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCSpotLight@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnAppearanceClear@CTCSpotLight@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnAppearanceDraw@CTCSpotLight@@UAE_NAAVCTCGraphicAppearance@NGraphicAppearance@@ABVCGraphicAppearanceDrawInfo@3@@Z=_Outside")
#pragma comment(linker, "/alternatename:?OnCreate@CTCSpotLight@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCSpotLight@@UAEXAAVCPersistContext@@_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?RegisterComponent@CTCGraphicAppearance@NGraphicAppearance@@QAEXAAVCAGraphicAppearanceComponent@2@@Z=_Outside")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Outside")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Outside")
