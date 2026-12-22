// Behaviour test for 0x00666850 CThingCreatureBase::GetPhonemeAnim: a model of the function with its callees stubbed. The map keys are numbers here, phoneme names in the game.
#include <cstdio>
#include <cstring>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)
struct SSubDefMapNode {
    SSubDefMapNode* m_pLeft;
    SSubDefMapNode* m_pParent;
    SSubDefMapNode* m_pRight;
    long            m_colour;
    long            m_key;
    void*           m_pValue;
};
static SSubDefMapNode g_nodes[3]; static SSubDefMapNode g_head; static int g_findCalls = 0;
struct CPhonemeAnimMap {
    SSubDefMapNode* m_pHead;
    SSubDefMapNode* find(long key) { ++g_findCalls; for (int i = 0; i < 3; ++i) if (g_nodes[i].m_key == key) return &g_nodes[i]; return m_pHead; }
    SSubDefMapNode* end() const { return m_pHead; }
};
static int g_destroyed = 0;
struct CSubDef {
    virtual void v000() {}
    virtual void Destroy() { ++g_destroyed; }
    long          m_refCount;
    unsigned char _pad08[0x58];
    CPhonemeAnimMap    m_map;
};
template <class T> struct SDefPointerModel {
    T* m_pDef;
    SDefPointerModel() : m_pDef(0) {}
    ~SDefPointerModel() { if (m_pDef) { if (--m_pDef->m_refCount == 0) m_pDef->Destroy(); } }
    T* operator->() const { return m_pDef; }
};
static CSubDef* g_subDef = 0; static int g_getSubDef = 0;
struct SBaseDefModel {
    bool GetSubDef(SDefPointerModel<CSubDef>* out);
};
bool SBaseDefModel::GetSubDef(SDefPointerModel<CSubDef>* out)
{
    ++g_getSubDef;
    if (!g_subDef)
        return false;
    ++g_subDef->m_refCount;
    out->m_pDef = g_subDef;
    return true;
}
struct SPhonemeAnimCreature {
    unsigned char               _pad00[0x70];
    SBaseDefModel*              PBaseDef;
    void* GetPhonemeAnim(long key);
};
void* SPhonemeAnimCreature::GetPhonemeAnim(long key)
{
    SDefPointerModel<CSubDef> subDef;
    PBaseDef->GetSubDef(&subDef);
    CSubDef* def = subDef.m_pDef;
    CPhonemeAnimMap* map = &def->m_map;
    SSubDefMapNode* it = map->find(key);
    void* result = it != map->end() ? it->m_pValue : 0;
    if (--def->m_refCount == 0) def->Destroy();
    subDef.m_pDef = 0;
    return result;
}
int main()
{
    static CSubDef sub; static SBaseDefModel base; static int values[3];
    sub.m_refCount = 1; sub.m_map.m_pHead = &g_head; g_subDef = &sub;
    for (int i = 0; i < 3; ++i) { g_nodes[i].m_key = 10 + i; g_nodes[i].m_pValue = &values[i]; }
    SPhonemeAnimCreature pc; memset(&pc, 0, sizeof(pc)); pc.PBaseDef = &base;
    CHECK(pc.GetPhonemeAnim(11) == &values[1]); CHECK(g_getSubDef == 1 && g_findCalls == 1); CHECK(sub.m_refCount == 1 && g_destroyed == 0);
    CHECK(pc.GetPhonemeAnim(99) == 0); CHECK(sub.m_refCount == 1);
    sub.m_refCount = 0; CHECK(pc.GetPhonemeAnim(12) == &values[2]); CHECK(g_destroyed == 1 && sub.m_refCount == 0);
    if (fails == 0) printf("00666850_TEST PASS\n"); else printf("00666850_TEST FAIL\n");
    return fails;
}