// Behaviour test for 0x0070B680, linked with the row object: the deleting destructor of CTCAnimationBase runs CTCBase::~CTCBase on the object, once, then frees the
// object when bit 0 of the flags is set and only then, and returns the object.
#include <stdio.h>
#include <stdlib.h>
#pragma comment(linker, "/alternatename:@RunRow@12=??_GCTCAnimationBase@@UAEPAXI@Z")
extern "C" void* __fastcall RunRow(void* self, int, unsigned int flags);
// The object of the row also holds the constructor and the class table; what they name is tied to NotCalled, which must never run.
extern "C" void __cdecl NotCalled() { printf("0070b680_TEST FAIL: a function that has no part in this one was called\n"); exit(3); }
#pragma comment(linker, "/alternatename:?AnimsCanBeIgnored@CTCAnimationBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCAnimationBase@@UBE?AW4ETCInterfaceType@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_NotCalled")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnFrameUpdate@CTCAnimationComplex@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetMeshAnims@CTCAnimationComplex@@UBEXAAVC3DAnimationBlendState@@0@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?GetInterpolatedMeshAnim@CTCAnimationComplex@@UBEXAAVC3DAnimationBlendState@@M@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCAnimationComplex@@UBE?AVCCharString@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCAnimationComplex@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnCreate@CTCAnimationComplex@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:??0CAnimateThing@@QAE@AAVCThing@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:??2@YAPAXI@Z=_NotCalled")
#pragma comment(linker, "/alternatename:??1CAnimateThing@@QAE@XZ=_NotCalled")

static int g_order = 0, g_destroyed = 0, g_freed = 0, g_wrong = 0;
static unsigned char g_object[512];

class CTCBase { public: virtual ~CTCBase(); };
CTCBase::~CTCBase() { g_destroyed = ++g_order; if ((void*)this != g_object) ++g_wrong; }
void __cdecl operator delete(void* p) { g_freed = ++g_order; if (p != g_object) ++g_wrong; }

static bool Run(unsigned int flags, bool frees)
{
    g_order = g_destroyed = g_freed = g_wrong = 0;
    void* r = RunRow(g_object, 0, flags);
    return r == g_object && g_wrong == 0 && g_destroyed == 1 && g_freed == (frees ? 2 : 0) && g_order == (frees ? 2 : 1);
}

int main()
{
    bool ok = Run(0, false) && Run(1, true) && Run(2, false) && Run(3, true) && Run(0xFFFFFFFE, false);
    if (!ok) { printf("0070b680_TEST FAIL\n"); return 1; }
    printf("PASS_0070b680\n");
    return 0;
}
