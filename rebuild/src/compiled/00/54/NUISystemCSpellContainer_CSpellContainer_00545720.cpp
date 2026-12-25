// NUISystem::CSpellContainer::CSpellContainer(long owner) -- CChangingStateComponent(owner), the three vtables, empty BaseSpells vector and NewSpell pair, then the position offset copied from the def (GetDataFromDef inlined)
// Leaf: ??0CSpellContainer@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00545720, length 136 bytes (`ret 4`).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50, the component's virtual slot 108 (+0x1b0,
// GetDef, CDefPointer by hidden pointer into the dead `owner` slot), the def's virtual slot 1 when its count reaches zero.
// Vtables 0x0124786C / 0x01247848 / 0x01247840 = NUISystem::CSpellContainer (rtti-vtables.tsv).
// Layout: Ego_r.pdb CSpellContainer minus 0x30 (retail CChangingStateComponent 0x15C): BaseSpells +0x15c (12-byte vector),
// NewSpell +0x168, EmptySlot +0x170 (not initialised), PositionOffset +0x174; the def's offset C2DVector at +0x142 (packed).
// Shape: the def read sits in an inline GetDataFromDef() helper (a virtual call written in the ctor body itself is bound
// statically); the CDefPointer dtor calls the def's inline ReleaseTemporary() with NO null test, whose DecRef/GetRefCount
// accessors live on the ref-count base at +4 -- that base adjustment is retail's `mov edx,[eax+4] ; mov ecx,eax ; add eax,4 ;
// dec edx ; cmp edx,edi ; mov [eax],edx` release (the shape GOTCHAS lists as a lane gap).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
#define FABLE_RETAIL_CSPELLCONTAINER_OVERRIDES
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CSpellContainer.h"
namespace NUISystem {
inline void CSpellContainer::GetDataFromDef()
{
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    PositionOffset = def->PositionOffset;
}

CSpellContainer::CSpellContainer(long def)
    : CChangingStateComponent(def)
{
    GetDataFromDef();
}
}
