// Links the row's object: CGameScriptInterface::FixMovieSequenceCamera sets CActionTalkBase::GlobalUseCameraTags to the opposite of its argument.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __fastcall Row(const void* self, int, bool fixed);
#pragma comment(linker, "/alternatename:@Row@12=?FixMovieSequenceCamera@CGameScriptInterface@@UBEX_N@Z")
extern "C" { unsigned char UseCameraTags[4]; }
#pragma comment(linker, "/alternatename:?GlobalUseCameraTags@CActionTalkBase@NTCScriptedControl@@0_NA=_UseCameraTags")
int main()
{
    int i; for (i = 0; i < 4; ++i) UseCameraTags[i] = 0xCC;
    Row(0, 0, true); CHECK(UseCameraTags[0] == 0); Row(0, 0, false); CHECK(UseCameraTags[0] == 1); Row(0, 0, true); CHECK(UseCameraTags[0] == 0);
    for (i = 1; i < 4; ++i) CHECK(UseCameraTags[i] == 0xCC);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CGameScriptInterface_0088e500_TEST PASS\n");
    return 0;
}
