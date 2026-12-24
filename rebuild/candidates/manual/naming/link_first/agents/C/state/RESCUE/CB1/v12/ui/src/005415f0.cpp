// NUISystem::CDynamicList::CDynamicList(long) -- CChangingStateComponent(def) base, the three vtables, the list state and the scrolling-children vector cleared, then GetDataFromDef()
// Leaf: ??0CDynamicList@NUISystem@@QAE@J@Z
// Retail: Fable.exe @ 0x005415F0, 90 bytes, thiscall `ret 4`, returns this.
// Identity: the stored vtables 0x01246E44 / 0x01246E20 / 0x01246E18 are RTTI .?AVCDynamicList@NUISystem@@ (bases
// CChangingStateComponent -> CComponent, CObserver at +4, CActionParam at +0x18); PDB `??0CDynamicList@NUISystem@@QAE@J@Z`;
// caller CManager::CreateComponent(long) 0x0041D783.
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) 0x0052CC50 (`??0CChangingStateComponent@NUISystem@@QAE@J@Z`);
// CDynamicList::GetDataFromDef() 0x00541390 (PDB `?GetDataFromDef@CDynamicList@NUISystem@@IAEXXZ`, protected).
// Layout: Ego_r.pdb CDynamicList minus 0x30 (retail CChangingStateComponent is 0x15C bytes): BInitialised +0x15C,
// PositionOffset +0x160 (left to GetDataFromDef), TopIndex +0x168, SelectionIndex +0x16C, NumVisible +0x170,
// ScrollingChildren vector<CComponent*> +0x174. Bases as RTTI .?AVCDynamicList@NUISystem@@ lists them
// (CChangingStateComponent -> CComponent -> CUIInterface @0, CObserver @4, CActionParam @0x18).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CDYNAMICLIST_MEMBERS
#define FABLE_RETAIL_CDYNAMICLIST_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CDynamicList.h"
namespace NUISystem {
// inline here, so that the deleting destructor of this unit expands it as 0x00541870 does
FABLE_FORCEINLINE CDynamicList::~CDynamicList()
{
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks

CDynamicList::CDynamicList(long def)
    : CChangingStateComponent(def)
    , BInitialised(0)
    , TopIndex(0)
    , SelectionIndex(0)
    , NumVisible(0)
{
    GetDataFromDef();
}
}
