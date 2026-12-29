// Behaviour test for 0x006C1BC0, linked with the row object: the deleting destructor of CTCBuyableHouse runs CTCBuyableHouse::~CTCBuyableHouse on the object, once, then frees the
// object when bit 0 of the flags is set and only then, and returns the object.
#include <stdio.h>
#include <stdlib.h>
#pragma comment(linker, "/alternatename:@RunRow@12=??_GCTCBuyableHouse@@UAEPAXI@Z")
extern "C" void* __fastcall RunRow(void* self, int, unsigned int flags);
// The object of the row also holds the constructor and the class table; what they name is tied to NotCalled, which must never run.
extern "C" void __cdecl NotCalled() { printf("006c1bc0_TEST FAIL: a function that has no part in this one was called\n"); exit(3); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBuyableHouse@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCBuyableHouse@@UBE?AVCCharString@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCBuyableHouse@@UBE?AW4ETCInterfaceType@@XZ=_NotCalled")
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
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBuyableHouse@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBuyableHouse@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBuyableHouse@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBuyableHouse@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBuyableHouse@@UAEXAAVCPersistContext@@_N@Z=_NotCalled")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_NotCalled")

static int g_order = 0, g_destroyed = 0, g_freed = 0, g_wrong = 0;
static unsigned char g_object[512];

// a class with a virtual destructor would bring a deleting destructor of its own into this file: the destructor is a plain function here
#pragma comment(linker, "/alternatename:??1CTCBuyableHouse@@UAE@XZ=@Destructor@4")
extern "C" void __fastcall Destructor(void* self) { g_destroyed = ++g_order; if (self != g_object) ++g_wrong; }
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
    if (!ok) { printf("006c1bc0_TEST FAIL\n"); return 1; }
    printf("CLandscapeBackgroundPatch_006c1bc0_TEST PASS\n");
    return 0;
}
