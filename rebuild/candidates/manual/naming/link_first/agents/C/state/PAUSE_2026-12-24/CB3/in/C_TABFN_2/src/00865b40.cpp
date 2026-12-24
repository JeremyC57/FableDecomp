// CCombatAction_GenericStrikeResponseKnockdownRecoverBase::IsOverrideableByActionOfSamePriority() const -- not while all hits are evaded
// Leaf: ?IsOverrideableByActionOfSamePriority@CCombatAction_GenericStrikeResponseKnockdownRecoverBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00865B40, 15 bytes, thiscall; slot 24 of four class tables (its own class 0x01271BAC, and three derived ones).
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function that called slot 45 through a table of its own.
// Callee: IsToEvadeAllHits (slot 45, here 0x00865B30), called through the class table.
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWNRECOVERBASE_RTTI_DECLS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CCombatAction_GenericStrikeResponseKnockdownRecoverBase.h"

bool CCombatAction_GenericStrikeResponseKnockdownRecoverBase::IsOverrideableByActionOfSamePriority() const
{
    return IsToEvadeAllHits() ? false : true;
}
