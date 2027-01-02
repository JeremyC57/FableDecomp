// Behaviour test for 0x006C4430 CTCFadeOutAndIn::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GCTCFadeOutAndIn@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_own_table=??_7CTCFadeOutAndIn@@6B@")
#pragma comment(linker, "/alternatename:_own_delete=??_GCTCFadeOutAndIn@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@dtor_b@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_not_called")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_E?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECTCFadeOutAndIn@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_not_called")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCFadeOutAndIn@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCFadeOutAndIn@@UBE?AVCCharString@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCFadeOutAndIn@@UBE?AW4ETCInterfaceType@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCFadeOutAndIn@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnRemove@CTCFadeOutAndIn@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?push_back@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z=_not_called")
static struct Call { char who; void* self; } gCalls[8]; static int gN;
static void note(char who, void* self) { if (gN < 8) { gCalls[gN].who = who; gCalls[gN].self = self; } ++gN; }
extern "C" void __fastcall dtor_b(void* self) { note('b', self); }        // ~CTCBase
void operator delete(void* p) { note('f', p); }
extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x006C4430
static int gFrees; static void* gList;
extern "C" void __cdecl free(void* p) { if (p && p == gList) ++gFrees; }
static void __fastcall destroy(void* self, int, unsigned int flags) { note(flags == 0 ? 'p' : '?', self); }      // slot 0 of a CIntelligentPointer
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
// The list FadingThings (+0x18) holds n pointers of 8 bytes each; the object's own ~vector (equal to 0x004406D0) destroys them in order and frees the storage.
int main()
{
    int ok = own_table[0] == (void*)own_delete; void* table[1] = { (void*)destroy };
    for (int n = 0; n < 4; ++n) for (unsigned int flags = 0; flags < 4; ++flags) {
        unsigned char obj[256]; std::memset(obj, 0x5A, sizeof obj);
        void* list[10]; for (int i = 0; i < 10; ++i) list[i] = i & 1 ? 0 : (void*)table;
        void** v = (void**)(obj + 0x18); v[0] = list; v[1] = list + 2 * n; v[2] = list + 10;
        gN = gFrees = 0; gList = list; void* r = target(obj, 0x1234, flags);
        ok &= r == obj && gN == n + 1 + (int)(flags & 1) && gFrees == 1;
        for (int k = 0; k < n; ++k) ok &= gCalls[k].who == 'p' && gCalls[k].self == list + 2 * k;
        ok &= gCalls[n].who == 'b' && gCalls[n].self == obj;
        if (flags & 1) ok &= gCalls[n + 1].who == 'f' && gCalls[n + 1].self == obj;
    }
    std::printf(ok ? "AUTO_TINY_006c4430_TEST PASS\n" : "006c4430_TEST FAIL\n");
    return ok ? 0 : 1;
}
