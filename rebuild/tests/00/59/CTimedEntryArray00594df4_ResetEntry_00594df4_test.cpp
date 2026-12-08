// Behaviour test for 0x00594DF4: STLport vector<CFadeInFadeOutBase>::resize(n) (shared stlport/fable_containers.h, engine/CFadeInFadeOutBase.h).
// resize(n) forwards to resize(n, CFadeInFadeOutBase()): on an empty vector it default-constructs one temporary and asks _M_fill_insert
// (here a recording stand-in for the out-of-line 0x00594A73) to append n copies of it at end().
// Pass: 00594df4_TEST PASS
#include <cstdio>
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
#include "stlport/fable_containers.h"
#include "engine/CFadeInFadeOutBase.h"
static int g_ctor = 0;
static unsigned g_n = 0;
static float g_in = 0.0f;
static CFadeInFadeOutBase* g_pos = (CFadeInFadeOutBase*)1;
CFadeInFadeOutBase::CFadeInFadeOutBase() { ++g_ctor; Active = false; FadeInTime = 1.5f; FadeOutTime = 2.5f; Closing = Opening = false; OpenTimer = CloseTimer = 0.0f; }
template<> void std::vector<CFadeInFadeOutBase>::_M_fill_insert(CFadeInFadeOutBase* pos, size_t n, const CFadeInFadeOutBase& x)
{
    g_pos = pos; g_n = n; g_in = x.FadeInTime;
}
int main()
{
    std::vector<CFadeInFadeOutBase> v;
    v.resize(3);
    if (g_ctor != 1 || g_n != 3 || g_in != 1.5f || g_pos != 0) { std::printf("00594df4_TEST FAIL\n"); return 1; }
    std::printf("00594df4_TEST PASS\n");
    return 0;
}
