// Behaviour test for 0x00D1E190 NScript::CQ_BreakSiegeScript::CImprisonedBanditLeader::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GCImprisonedBanditLeader@CQ_BreakSiegeScript@NScript@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=@base_dtor@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEntityScriptBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECImprisonedBanditLeader@CQ_BreakSiegeScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetParentScript@CImprisonedBanditLeader@CQ_BreakSiegeScript@NScript@@UBEPAVCScriptBase@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CImprisonedBanditLeader@CQ_BreakSiegeScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Main@CImprisonedBanditLeader@CQ_BreakSiegeScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CImprisonedBanditLeader@CQ_BreakSiegeScript@NScript@@EAEXXZ=_not_called")
void* operator new(unsigned int) { not_called(); return 0; }
static char gLog[16]; static int gN; static void* gDtorThis; static void* gFreed;
extern "C" void __fastcall base_dtor(void* self) { if (gN < 15) gLog[gN++] = 'd'; gDtorThis = self; }
void operator delete(void* p) { if (gN < 15) gLog[gN++] = 'f'; gFreed = p; }
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
int main()
{
    // bit 0 alone decides about the free; the base destructor runs first, once, on the same object
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    int ok = 1;
    for (int i = 0; i < 8; ++i) {
        unsigned char obj[28 + 16], was[28 + 16];
        std::memset(obj, 0x5A + i, sizeof obj); std::memcpy(was, obj, sizeof obj);
        std::memset(gLog, 0, sizeof gLog); gN = 0; gDtorThis = gFreed = 0;
        void* r = target(obj, 0x1234, kFlags[i]);
        ok &= r == obj && gDtorThis == obj && std::memcmp(obj, was, sizeof obj) == 0;
        ok &= kFlags[i] & 1 ? std::strcmp(gLog, "df") == 0 && gFreed == obj : std::strcmp(gLog, "d") == 0 && gFreed == 0;
    }
    std::printf(ok ? "PASS_00d1e190\n" : "00d1e190_TEST FAIL\n");
    return ok ? 0 : 1;
}
