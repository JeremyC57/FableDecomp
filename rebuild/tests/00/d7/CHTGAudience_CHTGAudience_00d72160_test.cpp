// Behaviour test for CQ_HangingTreeGoodScript::CHTG_Audience::CHTG_Audience (0x00D72160; T1B4 run p0d72160: the PDB signature, parent by reference, data as CScriptDataBase*): quest interface from the parent (+0x40),
// the thing copied, parent and master data stored, the three script things empty.
#include <cstdio>

static int g_baseCtors = 0, g_copies = 0;
class CBaseClass {
public:  CBaseClass() { ++g_baseCtors; } virtual ~CBaseClass() {} };
struct SCountBlock { long refs; };
struct CCountedPointer {
    void* m_pObject; SCountBlock* m_pCount;
    CCountedPointer() : m_pObject(0), m_pCount(0) {}
};
class CScriptThing : public CBaseClass { public:
    CCountedPointer PImp;
    CScriptThing() : CBaseClass() {}
    CScriptThing(const CScriptThing& o) : CBaseClass() { PImp = o.PImp; ++g_copies; }
};
class CGameScriptInterface { public: int dummy; };
struct CQ_HangingTreeGoodScript { CGameScriptInterface* Game; };
struct CQ_SunnyvaleMasterData { int dummy; };
class CScriptDataBase { public: int dummy; };
struct CEntityScriptRoot {
    virtual ~CEntityScriptRoot() {}
    CGameScriptInterface* PQuest;
    CEntityScriptRoot(CGameScriptInterface* q) : PQuest(q) {}
};
class CEntityScriptBase : public CEntityScriptRoot { public:
    CScriptThing Thing;
    CEntityScriptBase(CGameScriptInterface& game, const CScriptThing& thing) : CEntityScriptRoot(&game), Thing(thing) {}
};
struct CHTG_Audience : CEntityScriptBase {
    CQ_HangingTreeGoodScript* ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
    CScriptThing ChopBlockMarker, ExecutionerGuy, PrisonerGuy;
    CHTG_Audience(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
    {
        PMasterData = (CQ_SunnyvaleMasterData*)data;
    }
};

int main()
{
    CGameScriptInterface gsi; CQ_HangingTreeGoodScript parent; parent.Game = &gsi;
    CQ_SunnyvaleMasterData data; SCountBlock block; block.refs = 1;
    CScriptThing thing; thing.PImp.m_pObject = &data; thing.PImp.m_pCount = &block;
    g_baseCtors = 0;
    CHTG_Audience a(parent, (CScriptDataBase*)&data, thing);
    bool ok = a.PQuest == &gsi && a.ParentClass == &parent && a.PMasterData == &data && g_copies == 1
        && a.Thing.PImp.m_pObject == &data && a.ChopBlockMarker.PImp.m_pObject == 0 && a.ExecutionerGuy.PImp.m_pCount == 0
        && a.PrisonerGuy.PImp.m_pObject == 0 && g_baseCtors == 4;
    if (!ok) { std::printf("00d72160_TEST FAIL\n"); return 1; }
    std::printf("00d72160_TEST PASS\n");
    return 0;
}