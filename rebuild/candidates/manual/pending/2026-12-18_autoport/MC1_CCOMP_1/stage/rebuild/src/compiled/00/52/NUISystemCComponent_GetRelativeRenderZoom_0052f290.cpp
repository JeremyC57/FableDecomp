// NUISystem::CComponent::GetRelativeRenderZoom -- returns RelativeRenderZoom (+0x108) by value
// Leaf: ?GetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052F290, 24 bytes, thiscall. New manifest row (missing-code inventory, kit MC1_CCOMP_1): the body is a
//   vftable slot with no manifest line; the full-link probe found the leaf unresolved (2026-12-18, class (b) code).
// Identity: slot 119 of NUISystem::CComponent's primary vftable 0x0124608C holds 0x0052F290 (read from the image), the slot
//   engine/NUISystem_CComponent.h declares as GetRelativeRenderZoom; the spelling is a public of both Ego_r.pdb and FableWin.pdb, and the landed
//   vftable-emitting rows already reference it under that spelling.
// Layout: engine/NUISystem_CComponent.h (sizeof 0x134; Flags +0x12C, FlagsSetTwo +0x12E, DefIndex +0x130, RelativeRenderPosition +0xF8,
//   RelativeParentPosition +0x100, RelativeRenderZoom +0x108, RelativeParentZoom +0x110, PPositionParent +0x118, PParent +0xC8).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
C2DVector CComponent::GetRelativeRenderZoom()
{
    return RelativeRenderZoom;
}
}
