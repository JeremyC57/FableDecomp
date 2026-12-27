#if defined(FABLE_RETAIL_MINION_MOTHER_PROTECT_PASS33) && !defined(FABLE_ENGINE_MINION_MOTHER_PROTECT_H)
#define FABLE_ENGINE_MINION_MOTHER_PROTECT_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;

// Ego_r class layout, 28 bytes. IsRunnable overrides inherited slot 11.
class CAIStateGroup_MinionMotherProtectFamily : public CAIStateGroupBase {
public:
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONMOTHERPROTECTFAMILY_ALLOC_UNIT   // opt-in (account C, 2026-12-26), off by default: the other members that Ego_r.pdb and FableWin.pdb name and the Alloc file needs; declarations only, no layout change
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();          // 0x00901FD1
    virtual void Update();                                               // slot 12 0x00933BB0
#endif
    virtual bool IsRunnable();
private:
    CIntelligentPointer<const CThingCreatureBase> PEnemy;
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CAIStateGroup_MinionMotherProtectFamily) == 0x1c);
#endif
