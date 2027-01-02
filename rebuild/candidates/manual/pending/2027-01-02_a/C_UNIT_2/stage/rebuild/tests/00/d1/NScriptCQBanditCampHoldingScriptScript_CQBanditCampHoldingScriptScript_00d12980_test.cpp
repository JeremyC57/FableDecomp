// Behaviour test for 0x00D12980 NScript::CQ_BanditCampHoldingScriptScript::CQ_BanditCampHoldingScriptScript(CScriptDataBase* data, CGameScriptInterfaceBase& game). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@16=??0CQ_BanditCampHoldingScriptScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z")
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=@base_ctor@4")
#pragma comment(linker, "/alternatename:_own_table=??_7CQ_BanditCampHoldingScriptScript@NScript@@6B@")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=_not_called")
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
void operator delete(void*) { not_called(); }
static int gBase; static void* gBaseThis;
extern "C" void* __fastcall base_ctor(void* self) { ++gBase; gBaseThis = self; std::memset(self, 0x33, 0x48); return self; }   // writes over what came too early
extern "C" void* own_table[];                                       // the class table in the row's object
extern "C" void* __fastcall target(void* self, int, void* data, void* game);
int main()
{
    int ok = 1, data = 0, game = 0; unsigned int obj[0x48 / 4 + 4];
    std::memset(obj, 0x5A, sizeof obj);
    ok &= target(obj, 0x1234, &data, &game) == obj && gBase == 1 && gBaseThis == obj && obj[0] == (unsigned int)own_table;
    for (int i = 1; i < 0x40 / 4; ++i) ok &= obj[i] == 0x33333333u;
    ok &= obj[0x40 / 4] == (unsigned int)&game && obj[0x44 / 4] == (unsigned int)&data;
    for (int k = 0x48 / 4; k < 0x48 / 4 + 4; ++k) ok &= obj[k] == 0x5A5A5A5Au;
    std::printf(ok ? "00d12980_TEST PASS\n" : "00d12980_TEST FAIL\n");
    return ok ? 0 : 1;
}
