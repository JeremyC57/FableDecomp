#ifndef FABLE_ENGINE_CCREATUREACTION_KICKCREATURE_H
#define FABLE_ENGINE_CCREATUREACTION_KICKCREATURE_H
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CCreatureAction_KickCreature:public CCreatureActionBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_KICKCREATURE_COPY_CTOR
    // Opt-in (account C, 2026-12-25), off by default: the copy constructor, out of line in Fable.exe (compiler-generated in Ego_r.pdb and FableWin.pdb); Clone calls it.
    CCreatureAction_KickCreature(const CCreatureAction_KickCreature& other);                      // 0x00934000
#endif
 CCreatureAction_KickCreature(CThingCreatureBase&,CThingCreatureBase*);
 virtual void PerformAction();
 virtual CCreatureActionBase* Clone()const;
private:
 CIntelligentPointer<CThingCreatureBase> PTarget;
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CCreatureAction_KickCreature)==176);
#endif
