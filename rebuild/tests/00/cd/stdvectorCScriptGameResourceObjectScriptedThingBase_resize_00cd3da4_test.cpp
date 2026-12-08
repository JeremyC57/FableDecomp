// Behaviour test for 0x00CD3DA4 std::vector<CScriptGameResourceObjectScriptedThingBase>::resize(size_type): resize(n) forwards to
// resize(n, value) with a default-constructed element temporary that is alive during the call and destroyed right after it.
#include <stdio.h>
static int g_constructed = 0;
static int g_destroyed = 0;
static unsigned int g_count = 0;
static long g_valueTag = 0;
static int g_liveDuringCall = 0;
static int g_calls = 0;
struct CScriptGameResourceObjectScriptedThingBase {
    long m_tag;
    CScriptGameResourceObjectScriptedThingBase() : m_tag(77) { ++g_constructed; }
    ~CScriptGameResourceObjectScriptedThingBase() { ++g_destroyed; }
};
struct CScriptedThingBaseVector {
    CScriptGameResourceObjectScriptedThingBase* _M_start;
    CScriptGameResourceObjectScriptedThingBase* _M_finish;
    CScriptGameResourceObjectScriptedThingBase* _M_end_of_storage;
    void resize(unsigned int n, const CScriptGameResourceObjectScriptedThingBase& x)
    {
        ++g_calls; g_count = n; g_valueTag = x.m_tag; g_liveDuringCall = g_constructed - g_destroyed;
    }
    void resize(unsigned int n) { resize(n, CScriptGameResourceObjectScriptedThingBase()); }
};
int main()
{
    CScriptedThingBaseVector v; v._M_start = v._M_finish = v._M_end_of_storage = 0;
    int ok = 1;
    v.resize(12);
    ok &= g_calls == 1 && g_count == 12 && g_valueTag == 77 && g_liveDuringCall == 1 && g_constructed == 1 && g_destroyed == 1;
    v.resize(3);
    ok &= g_calls == 2 && g_count == 3 && g_liveDuringCall == 1 && g_constructed == 2 && g_destroyed == 2;
    printf(ok ? "00cd3da4_TEST PASS\n" : "00cd3da4_TEST FAIL\n");
    return ok ? 0 : 1;
}
