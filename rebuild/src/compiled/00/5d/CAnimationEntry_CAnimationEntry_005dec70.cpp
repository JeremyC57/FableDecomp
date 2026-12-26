// CAnimationEntry::CAnimationEntry(const CAnimationEntry& other, long transitionInTime) -- copy an animation entry and give the copy a fresh transition-in-time component
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DEC70, 135 bytes (+9 int3), __fastcall, ret 8, returns `this`.
// Leaf: ??0CAnimationEntry@@QAE@ABV0@J@Z
// Identity (agentFAM06): Ego_r.pdb / FableWin.pdb ??0CAnimationEntry@@QAE@ABV0@J@Z; callers the CCreatureAction_SheatheItemToInventory /
//   UnsheatheItemFromInventory / PlayAnimation constructors (bound to this spelling). Source unchanged but for the full leaf.
//   Catalog CIVCountedPointer_Assign was a placeholder.
// Callees: operator new 0x00BFEA1A, CAnimationEntry::AddComponent(CAnimComponentBase*) 0x005DEB40; the old
// component map's release is its virtual slot 1 (`call [eax+4]`).
// Layout: PDB CAnimationEntry (0x10, as the landed operator= 0x00471A09): BankIndex, CDefString AnimName,
// CDefString GroupName, CIVCountedPointer<CAnimComponentMap> Components. CAnimComponentTransitionInTime
// (vtable 0x01255670, engine/CAnimComponentTransitionInTime.h) is 12 bytes: vptr, IVRefCount,
// TransitionInTime (long).
// Shape: the members are default-constructed first (both CDefStrings -1 through one register, the
// counted pointer nulled with an immediate), then the body assigns `*this = other` through the inline
// memberwise operator= (three dwords, then the counted-pointer assignment with its inline release). The
// component is `new`ed: CIVCountedPointeeBase's inline constructor stores the count of 1 before the
// derived vtable (the base vtable store is dead), the null check yields 0 on failure, and the time is
// stored through the result after the join (no second null test), then handed to AddComponent.
void* operator new(unsigned int size);              // 0x00BFEA1A

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CANIMATIONENTRY_ADD_COMPONENT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSITION_CTOR
#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentTransitionInTime.h"

CAnimationEntry::CAnimationEntry(const CAnimationEntry& other, long transitionInTime)
{
    *this = other;
    CAnimComponentTransitionInTime* component = new CAnimComponentTransitionInTime;
    component->TransitionInTime = transitionInTime;
    AddComponent(component);
}
