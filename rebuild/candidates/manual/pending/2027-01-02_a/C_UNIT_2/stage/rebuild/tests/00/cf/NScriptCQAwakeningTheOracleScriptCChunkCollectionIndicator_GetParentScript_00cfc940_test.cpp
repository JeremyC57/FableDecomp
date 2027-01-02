// Behaviour test for 0x00CFC940 NScript::CQ_AwakeningTheOracleScript::CChunkCollectionIndicator::GetParentScript() const. It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@4=?GetParentScript@CChunkCollectionIndicator@CQ_AwakeningTheOracleScript@NScript@@UBEPAVCScriptBase@@XZ")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=_not_called")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_ECChunkCollectionIndicator@CQ_AwakeningTheOracleScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEntityScriptBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Main@CChunkCollectionIndicator@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CChunkCollectionIndicator@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_not_called")
void* operator new(unsigned int) { not_called(); return 0; }
void operator delete(void*) { not_called(); }
extern "C" void* __fastcall target(const void* self);
int main()
{
    int ok = 1; unsigned int obj[8], was[8];
    for (int i = 0; i < 8; ++i) was[i] = obj[i] = 0xB0000000u + i;
    ok &= target(obj) == (void*)0xB0000005u;                        // ParentClass at +0x14
    obj[5] = was[5] = 0; ok &= target(obj) == 0 && std::memcmp(obj, was, sizeof obj) == 0;
    std::printf(ok ? "PASS_00cfc940\n" : "00cfc940_TEST FAIL\n");
    return ok ? 0 : 1;
}
