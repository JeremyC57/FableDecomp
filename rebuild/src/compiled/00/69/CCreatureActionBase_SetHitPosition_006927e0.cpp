// Leaf: ?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z
// CCreatureActionBase::SetHitPosition(C3DVector) @ 0x006927E0: an empty virtual (retail: ret 0Ch, the by-value C3DVector popped).
// Identity: retail RTTI vftable placement, slot 42 of every CCreatureActionBase-derived vftable (397 tables, one slot
//   index, every class a descendant; rtti-vtables-full.tsv); Ego_r.pdb + FableWin.pdb ?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z.
// Flatten route (NF514, R513-3 step 0): was the free stand-in ?CCreatureActionBase_SetHitPosition@@YGXHHH@Z (__stdcall, three ints: the
//   same ret 0Ch); the class model is engine/CCreatureActionBase.h under FABLE_RETAIL_CCREATUREACTIONBASE, the preamble of the
//   landed sibling CCreatureActionBase_OnBlowBlocked_006927f0.cpp. Bytes unchanged.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
void CCreatureActionBase::SetHitPosition(C3DVector)
{}
