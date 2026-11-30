// Leaf: ?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z
// CCreatureActionBase::SetHitDirection(C3DVector) @ 0x006927D0: an empty virtual (retail: ret 0Ch, the by-value C3DVector popped).
// Identity: retail RTTI vftable placement, slot 41 of every CCreatureActionBase-derived vftable (397 tables, one slot
//   index, every class a descendant; rtti-vtables-full.tsv); Ego_r.pdb + FableWin.pdb ?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z.
// Flatten route (NF514, R513-3 step 0): was the free stand-in ?CCreatureActionBase_SetHitDirection@@YGXHHH@Z (__stdcall, three ints: the
//   same ret 0Ch); the class model is engine/CCreatureActionBase.h under FABLE_RETAIL_CCREATUREACTIONBASE, the preamble of the
//   landed sibling CCreatureActionBase_OnBlowBlocked_006927f0.cpp. Bytes unchanged.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
void CCreatureActionBase::SetHitDirection(C3DVector)
{}
