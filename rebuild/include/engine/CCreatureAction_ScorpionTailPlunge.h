#ifndef FABLE_ENGINE_CCREATUREACTION_SCORPIONTAILPLUNGE_H
#define FABLE_ENGINE_CCREATUREACTION_SCORPIONTAILPLUNGE_H
// CCreatureAction_ScorpionTailPlunge (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01286494, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. One member of its own, TargetPos (both PDBs). Fable.exe: Clone 0x008E4F60 allocates 0x120 bytes and
// the copy constructor 0x008E4F90 copies +0x114 to +0x11C; the constructor 0x008E4640 does not set it.
#include <stddef.h>
#include "engine/C3DVector.h"
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_ScorpionTailPlunge : public CCombatActionBase {
public:
    CCreatureAction_ScorpionTailPlunge(CThingCreatureBase& owner, CThingCreatureBase& target);   // 0x008E4640
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008E4F60
    virtual void FinishAction();   // slot 4 0x008C48A0
    virtual void Initialise();   // slot 12 0x008C3E90
    virtual void PerformAction();   // slot 3 0x008C4810
    C3DVector TargetPos;   // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_ScorpionTailPlunge) == 0x120);
FABLE_STATIC_ASSERT(offsetof(CCreatureAction_ScorpionTailPlunge, TargetPos) == 0x114);
#endif
