#ifndef FABLE_ENGINE_CCOMBATACTION_STRIKERESPONSEMAZEDOFORCEPUSH_H
#define FABLE_ENGINE_CCOMBATACTION_STRIKERESPONSEMAZEDOFORCEPUSH_H
// CCombatAction_StrikeResponseMazeDoForcePush (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x012625E4, 81 slots: slot 0 the deleting destructor, FinishAction 4 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCombatAction_StrikeResponseMazeDoForcePush : CCombatAction_GenericStrikeResponseBase. Layout: no member of its own (Ego_r.pdb).
#ifndef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
#define FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
class CThing;
class CCombatAction_StrikeResponseMazeDoForcePush : public CCombatAction_GenericStrikeResponseBase {
public:
#ifdef FABLE_RETAIL_CCOMBATACTION_STRIKERESPONSEMAZEDOFORCEPUSH_INLINE_CTOR
    CCombatAction_StrikeResponseMazeDoForcePush() { }    // 0x006F5690
#else
    CCombatAction_StrikeResponseMazeDoForcePush();    // 0x006F5690
#endif
private:
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x006F8390
public:
    virtual void FinishAction();    // slot 4, 0x008C2810
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_StrikeResponseMazeDoForcePush) == 0x148);
#endif
