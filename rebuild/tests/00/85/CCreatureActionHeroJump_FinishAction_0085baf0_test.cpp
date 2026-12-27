#include "rebuild_abi.h"
#include <cstdio>
// Naming (NF442, ruling q2): the row now calls the callee by its PDB spelling, so this double is respelt with it (callee only).
class CCombatActionBase { protected: virtual void FinishAction(); };
class CCreatureActionHeroJump : public CCombatActionBase { public: virtual void FinishAction(); };   // 0x0085BAF0
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; };   // 0x00A01B50 (Ego_r.pdb)

static int g_inner = 0, g_outer = 0;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { g_inner++; return 0; }
void CCombatActionBase::FinishAction() { g_outer++; }
int main()
{
    char buf[0x8 + 8];
    reinterpret_cast<CCreatureActionHeroJump*>(buf)->CCreatureActionHeroJump::FinishAction();
    if (g_inner != 1) { std::printf("BAD_INNER\n"); return 1; }
    if (g_outer != 1) { std::printf("BAD_OUTER\n"); return 1; }
    std::printf("DESTVAL_0085baf0_OK\n"); return 0;
}