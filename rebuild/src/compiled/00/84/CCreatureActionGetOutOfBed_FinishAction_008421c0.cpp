// CCreatureAction_GetOutOfBed::FinishAction() -- perform the action first if it has not been performed yet, then the base FinishAction
// Leaf: ?FinishAction@CCreatureAction_GetOutOfBed@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008421C0, 23 bytes: the PerformedAction byte (+0x62) test, the own virtual slot 3 (+0xc,
//   PerformAction) when clear, then a tail jump to CCreatureActionBase::FinishAction 0x00694430. Vftable slot 4 of 0x01276B0C
//   (RTTI .?AVCCreatureAction_GetOutOfBed@@).
// NF566 (2026-12-01; RN565-2, R499-2): onto engine/CCreatureAction_GetOutOfBed.h (FABLE_RETAIL_CCREATUREACTION_GETOUTOFBED: public virtual
//   FinishAction) over the retail CCreatureActionBase (FULL_MEMBERS: PerformedAction +0x62). Ego_r.pdb 0x0051C6D0 / FableWin.pdb
//   ?FinishAction@CCreatureAction_GetOutOfBed@@UAEXXZ. Slot reading (NF563-2): Ego_r vftable 0x01086A3C slot 4 is the same name; retail
//   slots 3 (0x00848F10 PerformAction) and 5 (0x00692850 IsPlayingAnimation) are agree_pdb. Second check (NF542-2): Ego_r's 24-byte twin
//   makes the same indirect call and tail-jumps to ?FinishAction@CCreatureActionBase@@UAEXXZ (FableWin calls it). The base call now binds
//   that PDB spelling (0x00694430's self) in place of the stand-in ?CCreatureAction_Base_FinishAction@@YIXPAVCCreatureAction_GetOutOfBed@@@Z.
//   Was the free stand-in ?CCreatureAction_GetOutOfBed_FinishAction@@YIXPAVCCreatureAction_GetOutOfBed@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_GETOUTOFBED
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_GetOutOfBed.h"
#pragma optimize("y", on)

void CCreatureAction_GetOutOfBed::FinishAction()
{
    if (!PerformedAction)
        PerformAction();
    CCreatureActionBase::FinishAction();
}
