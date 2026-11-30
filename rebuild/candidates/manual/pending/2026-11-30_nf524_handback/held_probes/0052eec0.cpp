// NUISystem::CComponent::GetTargetRelativeRenderPosition() const -- the component's target position, converted to back-buffer units when it
//   uses relative position, then scaled by the position parent's (else the parent's) relative render zoom and offset by its relative render
//   position unless it is position-independent
// Leaf: ?GetTargetRelativeRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n22, R520-2 port_onto_header): defined on the real class of engine/NUISystem_CComponent.h
//   (slot 122, the Ego_r.pdb / FableWin.pdb spelling), in the form of the landed twin 0x0052ECC0 GetTargetRelativeRenderZoom
//   (engine/NUISystem_CUIScreenUnitConverter.h, FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR: ConvertVector 0x0052E580). Virtuals
//   IsPositionIndependent (slot 102), IsUsingRelativePosition (slot 117), GetTargetRelativeRenderPosition (slot 122) and
//   GetTargetRelativeRenderZoom (slot 123) on the parent. Members TargetPosition +0x3c, PParent +0xc8, PPositionParent +0x118. Was the same
//   member on a local CComponent model (vtable-slot unions and forceinline helpers over engine/_quarantine/CComponent.h).
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR
#include "engine/C2DVector.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CUIScreenUnitConverter.h"
namespace NUISystem {
C2DVector CComponent::GetTargetRelativeRenderPosition() const
{
    C2DVector position = TargetPosition;
    if (IsUsingRelativePosition())
        position = CUIScreenUnitConverter::ConvertVector(position);
    CComponent* parent = PPositionParent;
    if (!parent)
        parent = PParent;
    if (parent && !IsPositionIndependent()) {
        if (!IsPositionIndependent()) {
            position.X *= parent->GetTargetRelativeRenderZoom().X;
            position.Y *= parent->GetTargetRelativeRenderZoom().Y;
            const C2DVector& base = parent->GetTargetRelativeRenderPosition();
            position.X += base.X;
            position.Y += base.Y;
        }
        return C2DVector(position.X, position.Y);
    }
    return position;
}
}
