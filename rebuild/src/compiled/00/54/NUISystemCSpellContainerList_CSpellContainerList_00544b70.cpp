// NUISystem::CSpellContainerList::CSpellContainerList(long owner) -- CChangingStateComponent(owner), the three vtables of this class, SpellSelectionChild / SpellContainers / InputDelay cleared, then GetDataFromDef()
// Leaf: ??0CSpellContainerList@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00544B70, length 78 bytes.
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50, GetDataFromDef @ 0x00544480 (on `this`).
// Vtables 0x012475C4 / 0x012475A0 / 0x01247598 (rtti-vtables.tsv: NUISystem::CSpellContainerList; RTTI bases CUIInterface @0, CObserver @4,
//   CActionParam @0x18). The five zero stores are SpellSelectionChild +0x168, the STLport vector SpellContainers' three words +0x170 and
//   InputDelay +0x1a4 (Ego_r +472).
// Header port (MC3_SPELLLIST_1): the local partial models were replaced by the shared engine/NUISystem_CSpellContainerList.h with the opt-ins
//   _VIRTUALS, _OFFSETS, _NEXT_SETTERS and _VTABLE (InputDelay, the virtual destructor 0x00544C10, Initialise 0x00544290, ChangeState
//   0x00544350, ProcessEvent 0x00544D20, AddChild 0x00545370 and the protected ScrollUp / ScrollDown, slots 151 / 152). This translation unit
//   stores the vptrs, so VC7.1 emits the class's three vftables here with its ??_G (0x005455F0) and the two this-adjusting ??_E thunks
//   0x005455D0 (+4) and 0x005455E0 (+0x18); those three are Option S thin rows of this file. Hand vftable check: 153 + 8 + 1 slots against
//   retail, every slot the retail address's function.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VTABLE
#include "engine/NUISystem_CSpellContainerList.h"
NUISystem::CSpellContainerList::CSpellContainerList(long owner)
    : CChangingStateComponent(owner), SpellSelectionChild(0), InputDelay(0)
{
    GetDataFromDef();
}
