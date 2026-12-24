// Behaviour test for 0x00C0F960 (PKCTRItemAdapter<CDeferredTrigger>, the adapter of PKCTRList<CDeferredTrigger>::ForEach): one destructor run and one free
#include <cstdio>
#include <cstdlib>
#include <new>
static int g_base = 0, g_freed = 0;
void operator delete(void* p) { ++g_freed; std::free(p); }
struct CTestItem { int m_visits; };
struct CTestVisitor { virtual void Visit(CTestItem* item) { ++item->m_visits; } };
struct CAdapterBase { virtual void Visit(void*) { } virtual ~CAdapterBase() { ++g_base; } };
struct CAdapter : public CAdapterBase {
    CTestVisitor* m_value;
    CAdapter(CTestVisitor* visitor) : m_value(visitor) { }
    virtual void Visit(void* item) { m_value->Visit(*static_cast<CTestItem**>(item)); }      // the list passes a reference to its entry
};
int main()
{
    CTestItem items[2] = { { 0 }, { 0 } }; CTestItem* entries[2] = { &items[0], &items[1] }; CTestVisitor visitor;
    void* block = std::malloc(sizeof(CAdapter)); CAdapter* adapter = new (block) CAdapter(&visitor); CAdapterBase* base = adapter;
    base->Visit(&entries[1]); base->Visit(&entries[1]); base->Visit(&entries[0]);
    bool ok = items[0].m_visits == 1 && items[1].m_visits == 2;
    delete base;                       // through slot 1, flag 1
    ok = ok && g_base == 1 && g_freed == 1;
    if (!ok) { std::printf("00c0f960_TEST FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00c0f960_TEST PASS\n");
    return 0;
}
