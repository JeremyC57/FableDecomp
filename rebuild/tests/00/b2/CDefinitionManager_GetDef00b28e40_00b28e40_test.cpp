// Test for 0x00B28E40 CDefinitionManager::GetDef<CEngineVideoOptionsDef>(name, out) const: the function under test comes from the object of its row, here it is only
// declared. The look-up by name is a recorder that hands out a counted def. The defs are objects of this test that are never freed.
#include <stdio.h>
#include "fable_string.h"
class CDefClassBase;
class CEngineVideoOptionsDef;
struct CTestDef {                               // vtable at +0, count at +4, as the row reads them
    virtual void v00(); virtual void Destroy();
    long m_count; int destroyed;
    CTestDef(long count) : m_count(count), destroyed(0) { }
};
void CTestDef::v00() { destroyed += 100; }
void CTestDef::Destroy() { ++destroyed; }
// a constructor and no destructor: the class is still returned through the hidden pointer, and this test never touches a count
template <class T> class CDefPointer { public: CTestDef* m_p; CDefPointer() { } CDefPointer(CTestDef* p) : m_p(p) { } };
class CDefinitionManager { public:
    CDefPointer<const CDefClassBase> GetPDefFromInstantiationName(const CCharString& name) const;
    template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const;     // the row
};
static CTestDef* g_give; static const void* g_name; static const void* g_this; static int g_calls;
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const
{
    ++g_calls; g_name = &name; g_this = this;
    if (g_give) ++g_give->m_count;
    return CDefPointer<const CDefClassBase>(g_give);
}
static int g_bad;
#define CHECK(c) do { if (!(c)) { printf("line %d: %s\n", __LINE__, #c); ++g_bad; } } while (0)
int main()
{
    static CDefinitionManager manager; static long nameStore[4]; const CCharString& name = *(const CCharString*)nameStore;
    CTestDef a(1), b(1), last(1);
    CDefPointer<const CEngineVideoOptionsDef> out; out.m_p = 0;
    g_give = 0;                                                             // no such def: false, out stays
    CHECK(!manager.GetDef<CEngineVideoOptionsDef>(name, &out) && out.m_p == 0 && g_calls == 1 && g_name == &name && g_this == &manager);
    out.m_p = &a; a.m_count = 2;
    CHECK(!manager.GetDef<CEngineVideoOptionsDef>(name, &out) && out.m_p == &a && a.m_count == 2);
    out.m_p = 0; a.m_count = 1; g_give = &a;                                // into an empty pointer: one more count
    CHECK(manager.GetDef<CEngineVideoOptionsDef>(name, &out) && out.m_p == &a && a.m_count == 2 && a.destroyed == 0);
    CHECK(manager.GetDef<CEngineVideoOptionsDef>(name, &out) && out.m_p == &a && a.m_count == 2 && a.destroyed == 0);    // the same def again
    g_give = &b;                                                            // another def: the old one loses its count
    CHECK(manager.GetDef<CEngineVideoOptionsDef>(name, &out) && out.m_p == &b && b.m_count == 2 && a.m_count == 1 && a.destroyed == 0);
    out.m_p = &last; g_give = &a;                                           // the old def had its last count: slot 1 of its table is called, once
    CHECK(manager.GetDef<CEngineVideoOptionsDef>(name, &out) && out.m_p == &a && last.m_count == 0 && last.destroyed == 1 && a.m_count == 2);
    puts(g_bad ? "00b28e40_TEST FAIL" : "00b28e40_TEST PASS");
    return g_bad != 0;
}
