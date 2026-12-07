#ifndef FABLE_ENGINE_CCREATUREACTION_SUMMONERSUMMONINTO_H
#define FABLE_ENGINE_CCREATUREACTION_SUMMONERSUMMONINTO_H
// New header (agent BEH40, uSS: the ctor 0x008CBCF0 and its one caller 0x0096E610 CAIStateGroup_SummonerSummon::Update), modelled on
// engine/CCreatureAction_NymphSummonOutOf.h: retail vftable 0x01282E34 equals NymphSummonOutOf's 0x01282354 in all 81 slots except this
// class's own slot 0 (deleting dtor 0x008CC410), slot 4 FinishAction 0x008CB060 and slot 11 Clone 0x008CC540. Ego_r.pdb sizeof 0x114, no
// members of its own. Names: ??0CCreatureAction_SummonerSummonInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (Ego_r 0x00903480 +
// FableWin 0x029F0790, public), ?FinishAction@..@@UAEXXZ (Ego_r 0x00903220 + FableWin 0x029F0970), ?Clone@..@@UBEPAVCCreatureActionBase@@XZ
// (Ego_r 0x00903A70 + FableWin 0x029F0850). Declarations only.
#include <stddef.h>
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO
#include "engine/CCombatActionBase.h"
class CThingCreatureBase;
class CThing;
class CCreatureAction_SummonerSummonInto : public CCombatActionBase {
public:
    CCreatureAction_SummonerSummonInto(CThingCreatureBase& creature, CThing& target);   // 0x008CBCF0
#ifdef FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO_OVERRIDES
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x008CC540
    virtual void FinishAction();                                         // slot 4 0x008CB060
#endif
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CCreatureAction_SummonerSummonInto) == 0x114);
#endif
#endif
