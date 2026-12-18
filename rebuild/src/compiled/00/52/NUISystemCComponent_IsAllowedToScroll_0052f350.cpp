// NUISystem::CComponent::IsAllowedToScroll -- true while the component is visible (render alpha), has a parent and the parent's target alpha is not zero. Callees: virtual GetRenderColour
//   (slot 27, +0x6C), GetParent (slot 52, +0xD0, called twice as retail does) and the parent's GetTargetColour (slot 56, +0xE0, by value)
// Leaf: ?IsAllowedToScroll@CComponent@NUISystem@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052F350, 72 bytes, thiscall. New manifest row (missing-code inventory, kit MC1_CCOMP_1): the body is a
//   vftable slot with no manifest line; the full-link probe found the leaf unresolved (2026-12-18, class (b) code).
// Identity: slot 98 of NUISystem::CComponent's primary vftable 0x0124608C holds 0x0052F350 (read from the image), the slot
//   engine/NUISystem_CComponent.h declares as IsAllowedToScroll; the spelling is a public of both Ego_r.pdb and FableWin.pdb, and the landed
//   vftable-emitting rows already reference it under that spelling.
// Layout: engine/NUISystem_CComponent.h (sizeof 0x134; Flags +0x12C, FlagsSetTwo +0x12E, DefIndex +0x130, RelativeRenderPosition +0xF8,
//   RelativeParentPosition +0x100, RelativeRenderZoom +0x108, RelativeParentZoom +0x110, PPositionParent +0x118, PParent +0xC8).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
bool CComponent::IsAllowedToScroll() const
{
    if (GetRenderColour().A && GetParent() && GetParent()->GetTargetColour().A)
        return true;
    return false;
}
}
