// Behaviour test for 0x00E33580 NScript::CV_ArcheryCompetitionScript::CAC_HighScorePost::OnPersist(CPersistContext&). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=?OnPersist@CAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@EAEXAAVCPersistContext@@@Z")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=_not_called")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_ECAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEntityScriptBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetParentScript@CAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@UBEPAVCScriptBase@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Main@CAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CAC_HighScorePost@CV_ArcheryCompetitionScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_not_called")
void* operator new(unsigned int) { not_called(); return 0; }
void operator delete(void*) { not_called(); }
extern "C" void __fastcall target(void* self, int, void* context);
int main()
{
    int ok = 1; unsigned int obj[10], was[10];
    for (int i = 0; i < 10; ++i) was[i] = obj[i] = 0xB0000000u + i;
    unsigned int context[4] = { 1, 2, 3, 4 }, same[4] = { 1, 2, 3, 4 };
    target(obj, 0x1234, context); ok &= std::memcmp(obj, was, sizeof obj) == 0 && std::memcmp(context, same, sizeof same) == 0;      // the function is empty: nothing is called, nothing changes
    std::printf(ok ? "PASS_00e33580\n" : "00e33580_TEST FAIL\n");
    return ok ? 0 : 1;
}
