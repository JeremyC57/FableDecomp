// CCreatureAction_DeclarePlayerACriminal::PerformAction() -- reads the acting creature through its intelligent pointer (PCreature +0x08);
//   the read is the only code retail keeps, so the call becomes a sibling jump to GetPItem
// Leaf: ?PerformAction@CCreatureAction_DeclarePlayerACriminal@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008492B0, 8 bytes (`add ecx,8 ; jmp CBaseIntelligentPointer::GetPItem 0x00A01B50`), thiscall;
//   vftable slot 3 of 0x0128F624 (RTTI .?AVCCreatureAction_DeclarePlayerACriminal@@). Callees: ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ.
// NF566 (2026-12-01; RN565-2, NF565 held row): onto engine/CCreatureAction_DeclarePlayerACriminal.h (both-PDB owner: public virtual void
//   PerformAction) over the retail CCreatureActionBase (FULL_MEMBERS: PCreature +0x08). Ego_r.pdb 0x005245C0 / FableWin.pdb 0x01DDAB70
//   ?PerformAction@CCreatureAction_DeclarePlayerACriminal@@UAEXXZ at slot 3 of their vftables; Ego_r's body is the same `add ecx,8 ; jmp
//   GetPItem` (NF542-2 call-sequence tie). Slot neighbours (NF563-2 / RN565-2): slot 2 0x00692DB0 agree_pdb, slot 4 0x00694430 agree_pdb in
//   the 0x008421C0 run. Was the row-local model ?PerformAction@CCreatureAction_DeclarePlayerACriminal@@UAEPAVCBaseObject@@XZ (the return
//   type the 8 bytes cannot show; the PDB returns void).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_DeclarePlayerACriminal.h"

void CCreatureAction_DeclarePlayerACriminal::PerformAction()
{
    PCreature.GetPItem();
}
