// Behaviour test for CTCCombat::SetPossibleQueuedAction(const CCreatureActionBase&) (0x007332A0; agent BEH35 port onto the Ego_r + FableWin spelling).
#include <cstdio>
class CCreatureActionBase { public: int id; };
class CThingCreatureBase { public:
    int m_queued; const CCreatureActionBase* m_last;
    bool HasQueuedActions() const { return m_queued > 0; }
    void AddQueuedAction(const CCreatureActionBase& action) { ++m_queued; m_last = &action; }
};
class CTCCombat { public:
    CThingCreatureBase* ParentCreature;
    bool SetPossibleQueuedAction(const CCreatureActionBase& action)
    {
        if (ParentCreature->HasQueuedActions()) {
            ParentCreature->AddQueuedAction(action);
            return true;
        }
        return false;
    }
};
int main()
{
    CCreatureActionBase a = { 1 };
    CThingCreatureBase c = { 0, 0 };
    CTCCombat t; t.ParentCreature = &c;
    if (t.SetPossibleQueuedAction(a) || c.m_queued != 0 || c.m_last != 0) { std::printf("007332a0_TEST FAIL\n"); return 1; }
    c.m_queued = 2;
    if (!t.SetPossibleQueuedAction(a) || c.m_queued != 3 || c.m_last != &a) { std::printf("007332a0_TEST FAIL\n"); return 1; }
    std::printf("007332a0_TEST PASS\n");
    return 0;
}