// Behaviour test for 0x004DCD0F, linked with the row object: the deleting destructor of CTCKrakenTentacle runs the destructor (DummyName, the three
// thing pointers, the def pointer, CTCBase), frees the object when bit 0 of the flags is set and only then, and returns the object.
#include <stdio.h>
#include <stdlib.h>
#pragma comment(linker, "/alternatename:@RunRow@12=??_GCTCKrakenTentacle@@UAEPAXI@Z")
extern "C" void* __fastcall RunRow(void* self, int, unsigned int flags);
// The object of the row also holds the constructor and the class table; what they name is tied to NotCalled, which must never run.
extern "C" void __cdecl NotCalled() { printf("004dcd0f_TEST FAIL: a function that has no part in this one was called\n"); exit(3); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCKrakenTentacle@@UBE?AVCCharString@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCKrakenTentacle@@UBE?AW4ETCInterfaceType@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnDie@CTCKrakenTentacle@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCKrakenTentacle@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCKrakenTentacle@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCKrakenTentacle@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_NotCalled")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_NotCalled")

static unsigned char g_object[0x50];
static int g_step[8], g_steps = 0;                              // what ran: offset of the member; 0x100 the def, 0x200 the base, 0x300 the memory
static void Step(int what) { if (g_steps < 8) g_step[g_steps++] = what; }
static int At(const void* p) { return (int)((const unsigned char*)p - g_object); }

class CCharString { public: ~CCharString(); };
CCharString::~CCharString() { Step(At(this)); }
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Step(At(this)); }
class CTCBase { public: virtual ~CTCBase(); };
CTCBase::~CTCBase() { Step(At(this) + 0x200); }
void __cdecl operator delete(void* p) { Step(At(p) + 0x300); }

class CDef { public:                                            // the pointee: count at +4, slot 1 lets it go
    long Count;
    virtual void Slot0() { Step(-1); }
    virtual void Release() { Step(0x100); }
};

static bool Run(CDef* def, long count, unsigned int flags)
{
    static const int member[4] = { 0x48, 0x20, 0x18, 0x10 };    // DummyName, PRippleEffect, PObstruction, PKraken
    if (def) def->Count = count;
    *(CDef**)(g_object + 0x0C) = def;                           // PTentacleDef
    g_steps = 0;
    void* r = RunRow(g_object, 0, flags);
    int n = 0;
    for (int i = 0; i < 4; ++i) if (g_step[n++] != member[i]) return false;
    if (def && count == 1 && g_step[n++] != 0x100) return false;
    if (g_step[n++] != 0x200) return false;
    if ((flags & 1) && g_step[n++] != 0x300) return false;
    return g_steps == n && *(CDef**)(g_object + 0x0C) == 0 && (!def || def->Count == count - 1) && r == g_object;
}

int main()
{
    static CDef def;
    int bad = 0;
    if (!Run(&def, 1, 0)) bad |= 1;
    if (!Run(&def, 2, 1)) bad |= 2;
    if (!Run(0, 0, 2)) bad |= 4;
    if (!Run(&def, 1, 3)) bad |= 8;
    if (bad) { printf("004dcd0f_TEST FAIL %d\n", bad); return 1; }
    printf("AUTO_TINY_004dcd0f_TEST PASS\n");
    return 0;
}
