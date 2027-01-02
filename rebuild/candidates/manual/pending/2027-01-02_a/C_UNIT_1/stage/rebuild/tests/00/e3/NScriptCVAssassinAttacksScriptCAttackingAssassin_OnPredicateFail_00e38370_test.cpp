// Behaviour test for 0x00E38370 NScript::CV_AssassinAttacksScript::CAttackingAssassin::OnPredicateFail(). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@4=?OnPredicateFail@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=_not_called")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_ECAttackingAssassin@CV_AssassinAttacksScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEntityScriptBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetParentScript@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@UBEPAVCScriptBase@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Main@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_not_called")
void* operator new(unsigned int) { not_called(); return 0; }
void operator delete(void*) { not_called(); }
extern "C" void __fastcall target(void* self);
int main()
{
    int ok = 1; unsigned int obj[8], was[8];
    for (int i = 0; i < 8; ++i) was[i] = obj[i] = 0xB0000000u + i;
    target(obj); ok &= std::memcmp(obj, was, sizeof obj) == 0;      // the function is empty: nothing is called, nothing changes
    std::printf(ok ? "PASS_00e38370\n" : "00e38370_TEST FAIL\n");
    return ok ? 0 : 1;
}
