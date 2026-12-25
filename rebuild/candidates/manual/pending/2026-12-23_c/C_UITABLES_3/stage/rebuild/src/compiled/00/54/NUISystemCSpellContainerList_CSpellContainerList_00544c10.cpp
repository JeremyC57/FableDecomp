// NUISystem::CSpellContainerList::~CSpellContainerList() -- stop observing the front-end manager, send it a fresh action of type 0xd3 (through a
//   temporary counted pointer), free the SpellContainers storage, then the CChangingStateComponent destructor.
// Leaf: ??1CSpellContainerList@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00544C10, length 259 bytes (called by the deleting destructor 0x005455F0).
// Callees: CManager::GetInstance @ 0x0041E5F2 (static `__fastcall`, twice), its virtual slots 5 RemoveObserver(CObserver*) (+0x14) and 14
//   ExecuteAction(const CCountedPointer<CAction>&) (+0x38), operator new @ 0x00BFEA1A (the 0x10-byte CAction and the 12-byte count block), malloc @
//   0x00BFEA0E (the two list heads), the block's destroy function 0x00429F43 (stored, and called through the block), operator delete @ 0x00BFE9BC, free @
//   0x00BFEA14 (vector storage), NUISystem::CChangingStateComponent::~CChangingStateComponent @ 0x0052CCF0. Vtables 0x012475C4 / 0x012475A0 / 0x01247598 =
//   NUISystem::CSpellContainerList (rtti-vtables.tsv).
// Layout: Ego_r.pdb CSpellContainerList members 0x30 lower in retail (CChangingStateComponent ends at +0x15c): SpellContainers (vector<CComponent*>, 12
//   bytes) +0x170. NUISystem::CAction (landed ~CAction 0x0053FD00): ActionType +0, the head-only lists UIActionParams +4 / ThingActionParams +8, Valid
//   +0xc.
// Shape: the three vtable stores, the observer base (+4) handed to RemoveObserver, then `CCountedPointer<CAction> action(new CAction)` with every
//   constructor inline (`__forceinline`: CAction, its two list heads built in a local node, the count block; the block reads the object back through the
//   pointer), the type stored through the pointer, ExecuteAction by reference, the inline counted release (block re-read from its frame word), the
//   vector's null-tested free; one ebx zero.
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CACTION_INLINE_CTOR
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/NUISystem_CSpellContainerList.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CSpellContainerList::~CSpellContainerList()
{
    CManager::GetInstance()->RemoveObserver(this);
    CCountedPointer<CAction> action(new CAction());
    action->ActionType = static_cast<EActionType>(0xd3);
    CManager::GetInstance()->Action(action);
}
}
// VC7.1 gives template members the state at the end of the file
#pragma optimize("s", on)
