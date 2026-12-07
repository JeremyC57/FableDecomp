// Behaviour test for CCombatActionBase::GetCombatManager() (0x00856B10): the creature behind the CIntelligentPointer at +0x8, then that
// creature's own GetCombatManager() (a reference).
#include <cstdio>
class CCombatManager { public: int id; };
class CThingCreatureBase { public: CCombatManager* mgr; CCombatManager& GetCombatManager() { return *mgr; } };
struct CIntelligentPointerCreature { void* vptr; CThingCreatureBase* item; CThingCreatureBase* operator->() const { return item; } };
class CCombatActionBase {
public:
    void* vptr; long pad04;
    CIntelligentPointerCreature PCreature;                       // +0x08
    CCombatManager& GetCombatManager() { return PCreature->GetCombatManager(); }
};
int main()
{
    CCombatManager m; m.id = 5; CThingCreatureBase c; c.mgr = &m;
    CCombatActionBase a; a.PCreature.item = &c;
    if ((char*)&a.PCreature - (char*)&a != (long)(2 * sizeof(void*)) || &a.GetCombatManager() != &m || a.GetCombatManager().id != 5) { std::printf("00856b10_TEST FAIL\n"); return 1; }
    std::printf("00856b10_TEST PASS\n");
    return 0;
}
