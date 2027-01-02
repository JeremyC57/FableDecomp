// Behaviour test for 0x007C9EB0 CTCCreatureGeneratorCreator::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GCTCCreatureGeneratorCreator@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_own_table=??_7CTCCreatureGeneratorCreator@@6B@")
#pragma comment(linker, "/alternatename:_own_delete=??_GCTCCreatureGeneratorCreator@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@dtor_a@4")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@dtor_b@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_not_called")
#pragma comment(linker, "/alternatename:??_E?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECTCCreatureGeneratorCreator@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_not_called")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCCreatureGeneratorCreator@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCCreatureGeneratorCreator@@UBE?AVCCharString@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCCreatureGeneratorCreator@@UBE?AW4ETCInterfaceType@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCCreatureGeneratorCreator@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCCreatureGeneratorCreator@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnCreate@CTCCreatureGeneratorCreator@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCCreatureGeneratorCreator@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCCreatureGeneratorCreator@@MAEXAAVCPersistContext@@_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_not_called")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_not_called")
static struct Call { char who; void* self; } gCalls[8]; static int gN;
static void note(char who, void* self) { if (gN < 8) { gCalls[gN].who = who; gCalls[gN].self = self; } ++gN; }
extern "C" void __fastcall dtor_a(void* self) { note('a', self); }        // ??1CBaseIntelligentPointer@@UAE@XZ
extern "C" void __fastcall dtor_b(void* self) { note('b', self); }        // ??1CTCBase@@UAE@XZ
void operator delete(void* p) { note('f', p); }
extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x007C9EB0
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
int main()
{
    // the destructors run first, each once, in the order of Fable.exe; bit 0 alone decides about the free
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    static const struct { char who; int offset; } kOrder[] = { { 'a', 17 }, { 'b', 0 } };
    int ok = 1; const int n = sizeof kOrder / sizeof kOrder[0];
    for (int i = 0; i < 8; ++i) {
        unsigned char obj[256], was[256];
        std::memset(obj, 0x5A + i, sizeof obj); std::memcpy(was, obj, sizeof obj);
        std::memset(gCalls, 0, sizeof gCalls); gN = 0;
        void* r = target(obj, 0x1234, kFlags[i]);
        ok &= r == obj && std::memcmp(obj, was, sizeof obj) == 0 && gN == n + (int)(kFlags[i] & 1);
        for (int k = 0; k < n; ++k) ok &= gCalls[k].who == kOrder[k].who && gCalls[k].self == obj + kOrder[k].offset;
        if (kFlags[i] & 1) ok &= gCalls[n].who == 'f' && gCalls[n].self == obj;
    }
    ok &= own_table[0] == (void*)own_delete;            // slot 0 of the class table leads to this function
    std::printf(ok ? "AUTO_TINY_007c9eb0_TEST PASS\n" : "007c9eb0_TEST FAIL\n");
    return ok ? 0 : 1;
}
