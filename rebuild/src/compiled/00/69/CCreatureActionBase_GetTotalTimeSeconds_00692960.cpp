// CCreatureActionBase::GetTotalTimeSeconds() const -- the duration in seconds of the action's animation: the creature's
// GetAnimDuration of this action's animation index (virtual slot 7)
// Leaf: ?GetTotalTimeSeconds@CCreatureActionBase@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00692960: PCreature.Get() (GetPItem 0x00A01B50, PCreature at +0x08), the virtual slot 7
//   (GetAnimationIndex, 0x00692870), then CThingCreatureBase::GetAnimDuration 0x006627F0 (the index pushed, the duration in st0).
// Identity: Ego_r.pdb 0x005192C0 + FableWin.pdb 0x01DB64C0 ?GetTotalTimeSeconds@CCreatureActionBase@@UBEMXZ (public virtual const);
//   retail vftable slot 44, one index in all 102 tables that hold 0x00692960 (all CCreatureActionBase descendants; NF514 SLOTS_CAB.tsv).
// Name fix (NF515, F514-3): was the free __fastcall stand-in ?CCreatureActionBase_GetTotalTimeSeconds@@YIMPBVCCreatureActionBase@@@Z on
//   the header's flat branch with a made-up slot view and a stand-in callee ?Convert@TimeConverter@@QAEMH@Z. Now the member on the
//   retail branch with FULL_MEMBERS (the landed sibling 0x00692670's define block; PCreature is the Ego_r
//   CIntelligentPointer<CThingCreatureBase>), slot 7 called by its landed self's name (RHP16-1), and the callee by its PDB name
//   ?GetAnimDuration@CThingCreatureBase@@QBEMJ@Z (Ego_r + FableWin; the landed self of 0x006627F0) under the landed
//   FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY / _ANIMDURATION declaration opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMDURATION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"

float CCreatureActionBase::GetTotalTimeSeconds() const
{
    CThingCreatureBase* creature = PCreature.Get();
    return creature->GetAnimDuration(GetAnimationIndex());
}
