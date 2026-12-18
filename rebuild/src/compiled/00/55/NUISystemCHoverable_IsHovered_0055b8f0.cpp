// NUISystem::CHoverable::IsHovered(C2DBoxI&) const -- is the box's top-left inside the component's transformed bounds (half-open on both axes)
// Leaf: ?IsHovered@CHoverable@NUISystem@@MBE_NAAVC2DBoxI@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055B8F0, 163 bytes; vtable slot 142 of NUISystem::CHoverable (0x0124BFB4) and of every derived component vtable.
// Callees: CComponent::GetTargetRelativeRenderPosition / GetTargetRelativeRenderZoom (slots 122 / 123, C2DVector through the hidden pointer),
//   CComponent::GetBoundingBox (slot 24, C2DBoxF); _ftol2 (0x00BFEA70) for the four float -> long conversions.
// Names (PLAN6 producer P3, kit P3_CLK_1): Ego_r.pdb + FableWin.pdb ?IsHovered@CHoverable@NUISystem@@MBE_NAAVC2DBoxI@@@Z (protected virtual, global C2DBoxI).
//   Ported onto engine/NUISystem_CClickable.h (the real class: IsHovered is declared there); was the row's own non-virtual
//   ?IsHovered@CHoverable@NUISystem@@QBE_NAUC2DBoxI@2@@Z on a local derived model of the flat engine/CHoverable.h with vtable slot unions.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DBOXF
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"
#include "engine/C2DBoxF.h"
#include "engine/C2DBoxI.h"

namespace NUISystem {
bool CHoverable::IsHovered(C2DBoxI& mouse) const
{
    C2DVector position = GetTargetRelativeRenderPosition();
    C2DVector zoom = GetTargetRelativeRenderZoom();
    C2DBoxF bounds = GetBoundingBox();
    C2DCoordI topLeft(position.X + bounds.TLX, position.Y + bounds.TLY);
    C2DCoordI bottomRight(bounds.BRX * zoom.X + position.X, bounds.BRY * zoom.Y + position.Y);
    long x = mouse.TLX, y = mouse.TLY;
    if (x >= topLeft.X && x < bottomRight.X && y >= topLeft.Y && y < bottomRight.Y)
        return true;
    return false;
}
}
