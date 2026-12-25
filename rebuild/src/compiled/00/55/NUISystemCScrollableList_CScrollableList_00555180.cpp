// NUISystem::CScrollableList::CScrollableList(long) -- a changing-state UI component whose scroll state (three dwords, two flags) starts cleared
// Leaf: ??0CScrollableList@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00555180, 70 bytes (+10 int3 padding). Manifest label
// "CTCHeroPodium::CTCHeroPodium" is propagated from an unrelated body: the three vtables stored are
// NUISystem::CScrollableList's (0x0124A72C primary, 0x0124A708 for the base at +4, 0x0124A700 for the base at
// +0x18 -- rtti-vtables.tsv); callers 0x0041D3D2 and 0x00556358.
// Callee: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50.
//
// Shape: a speed TU (argument loaded into eax and pushed, register zero `xor eax,eax`), unlike the size-optimised
// CYesNo/COk siblings; the zero stores (+0x16C, +0x170, +0x174 dwords, +0x178/+0x179 bytes) precede the three
// vtable stores (init-list members of the most-derived class). The 16 bytes at +0x15C..+0x16C are left alone by
// the constructor (plain data the list fills later).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSCROLLABLELIST_OVERRIDES
#include "engine/NUISystem_CScrollableList.h"
namespace NUISystem {
CScrollableList::CScrollableList(long def)
    : CChangingStateComponent(def)
    , ScrollTimer(0.0f)
    , PUpArrow(0)
    , PDownArrow(0)
    , UpArrowActive(false)
    , DownArrowActive(false)
{
}
}
