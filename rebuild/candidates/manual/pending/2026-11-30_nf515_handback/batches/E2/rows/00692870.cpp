// CCreatureActionBase::GetAnimationIndex() const -- the bank index of the action's animation entry (PAnimEntry->BankIndex)
// Leaf: ?GetAnimationIndex@CCreatureActionBase@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00692870, 6 bytes: two dword loads through `this`+0x74 (PAnimEntry.Data) and +0 (BankIndex), `ret`.
// Identity: Ego_r.pdb 0x005191D0 + FableWin.pdb 0x01DB7A90 ?GetAnimationIndex@CCreatureActionBase@@UBEJXZ (public virtual const, long);
//   retail CCreatureActionBase vftable 0x01259D24 slot 7, one index in all 102 tables that hold 0x00692870 (all CCreatureActionBase
//   descendants; NF514 SLOTS_CAB.tsv); the ctor rows 0x00693B30 / 0x00693DC0 bind this spelling.
// Name fix (NF515, F514-3): was a generated tiny-body stand-in (`class CCreatureActionBase { _pad[0x74]; CTarget* m_pTarget;
//   void* GetAnimationIndex(); }`, self ?GetAnimationIndex@CCreatureActionBase@@QAEPAXXZ). Now on engine/CCreatureActionBase.h's retail
//   branch with FULL_MEMBERS (the define block of the landed sibling 0x00692670), where +0x74 is the Ego_r member
//   CCountedPointer<CAnimationEntry> PAnimEntry, and engine/CAnimationEntry.h (Ego_r: long BankIndex +0x00).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CAnimationEntry.h"

long CCreatureActionBase::GetAnimationIndex() const
{
    return PAnimEntry->BankIndex;
}
