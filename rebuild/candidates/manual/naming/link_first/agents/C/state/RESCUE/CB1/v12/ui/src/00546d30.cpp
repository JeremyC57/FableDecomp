// NUISystem::CTextContainer::CTextContainer(long owner) -- CChangingStateComponent(owner), the three vtables of this class, then GetDataFromDef() fills Window from the def
// Leaf: ??0CTextContainer@NUISystem@@QAE@J@Z
// Retail: Fable.exe @ 0x00546D30, 46 bytes (+ int3 padding). Vtables 0x01248064 / 0x0124803C / 0x01248034 are
// NUISystem::CTextContainer (rtti-vtables.tsv).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50 (manifest "CDraggableInto"),
// NUISystem::CTextContainer::GetDataFromDef @ 0x00546CD0 (on `this`, in the body).
// Shape: the landed CZoomingComponent constructor (0x00546B00) without member initialisers: base call, `mov ecx,esi`,
// Retail layout = Ego_r.pdb minus 0x30 (Window +0x15C; retail CChangingStateComponent 0x15C bytes, PDB 0x18C).
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CTEXTCONTAINER_MEMBERS
#define FABLE_RETAIL_CTEXTCONTAINER_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CTextContainer.h"
namespace NUISystem {
// inline here, so that the deleting destructor of this unit expands it as 0x00546F00 does
FABLE_FORCEINLINE CTextContainer::~CTextContainer()
{
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks

CTextContainer::CTextContainer(long def)
    : CChangingStateComponent(def)
{
    GetDataFromDef();
}
}
