// Behaviour test for 0x00D12C90 NScript::CQ_BanditCampHoldingScriptScript::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GCQ_BanditCampHoldingScriptScript@NScript@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=@base_dtor@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_E?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECQ_BanditCampHoldingScriptScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?Init@CQ_BanditCampHoldingScriptScript@NScript@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Main@CQ_BanditCampHoldingScriptScript@NScript@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?RegisterMain@CQ_BanditCampHoldingScriptScript@NScript@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_not_called")
class CPersistContext { public: template <class T> void Transfer(const char* name, T& value, const T& standard); };
template <> void CPersistContext::Transfer<bool>(const char*, bool&, const bool&) { not_called(); }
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
        unsigned char obj[72 + 16], was[72 + 16];
        std::memset(obj, 0x5A + i, sizeof obj); std::memcpy(was, obj, sizeof obj);
        std::memset(gLog, 0, sizeof gLog); gN = 0; gDtorThis = gFreed = 0;
        void* r = target(obj, 0x1234, kFlags[i]);
        ok &= r == obj && gDtorThis == obj && std::memcmp(obj, was, sizeof obj) == 0;
        ok &= kFlags[i] & 1 ? std::strcmp(gLog, "df") == 0 && gFreed == obj : std::strcmp(gLog, "d") == 0 && gFreed == 0;
    }
    std::printf(ok ? "CLandscapeBackgroundPatch_00d12c90_TEST PASS\n" : "00d12c90_TEST FAIL\n");
    return ok ? 0 : 1;
}
