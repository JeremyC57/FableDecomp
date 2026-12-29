// Behaviour test for 0x00669230 CThingDeadCreature::SetKiller(const CThingCreatureBase*), linked with the row object. The four functions of
// CBaseIntelligentPointer are stubs that keep the item and count: the killer goes through one local pointer into PKiller (+0xD8), the local
// is destroyed once, and nothing else in the creature changes.
#include <cstdio>
#include <cstring>

class CBaseObject;
class CThingCreatureBase;
class CBaseIntelligentPointer { public:
    CBaseIntelligentPointer();
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;
    void SetPItem(CBaseObject* item);
    void* PData;
};
static int g_ctor = 0, g_dtor = 0, g_get = 0, g_set = 0;
static void* g_local = 0; static void* g_dead = 0; static void* g_target[4];
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++g_ctor; g_local = this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_dtor; g_dead = this; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++g_get; return (CBaseObject*)PData; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { if (g_set < 4) g_target[g_set] = this; ++g_set; PData = item; }

class CThingDeadCreature { public: void SetKiller(const CThingCreatureBase* pkiller); };

static unsigned char body[0xf0], before[0xf0];
static bool Run(const void* killer)
{
    unsigned i;
    for (i = 0; i < sizeof body; ++i) body[i] = before[i] = (unsigned char)(i * 7 + 3);
    g_ctor = g_dtor = g_get = g_set = 0; g_local = g_dead = 0;
    ((CThingDeadCreature*)body)->SetKiller((const CThingCreatureBase*)killer);
    if (*(const void**)(body + 0xdc) != killer) return false;                       // PKiller.PData
    if (memcmp(body, before, 0xdc) != 0 || memcmp(body + 0xe0, before + 0xe0, 0x10) != 0) return false;
    return g_ctor == 1 && g_dtor == 1 && g_get == 1 && g_set == 2 && g_dead == g_local
        && g_target[0] == g_local && g_target[1] == body + 0xd8;
}

int main()
{
    int a, b;
    if (!Run(&a) || !Run(&b) || !Run(0)) { std::printf("00669230_TEST FAIL\n"); return 1; }
    std::printf("00669230_TEST PASS\n");
    return 0;
}
