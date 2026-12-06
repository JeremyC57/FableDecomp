// NUISystem::CComponent::GetTargetRelativeRenderPosition() const -- the target position, converted to screen units when the component
//   uses relative positions, then moved into its position parent's (else its parent's) space unless it is position-independent.
// Leaf: ?GetTargetRelativeRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052EEC0, 285 bytes, thiscall, `ret 4` (hidden result).
// Respell (agent DEF21, 2026-12-06; DEF20 slot-conflict follow-up): slot 122 of all 43 CComponent-derived vftables (rtti-vtables-full.tsv),
//   header slot 122 (Ego_r + FableWin ?GetTargetRelativeRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ, virtual const). Was a
//   row-local _quarantine model (QBE self, hand-indexed vftable calls through a member-pointer union, padded offsets). Now the shared
//   header's virtuals: IsUsingRelativePosition slot 117 (+0x1D4), IsPositionIndependent slot 102 (+0x198), GetTargetRelativeRenderZoom
//   slot 123 (+0x1EC), GetTargetRelativeRenderPosition slot 122 (+0x1E8); ConvertVector 0x0052E580 out of line
//   (FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR); C2DVector::operator+= (FABLE_RETAIL_C2DVECTOR, as the landed CComponent-header rows
//   0x00547050 / 0x0054CBF0). Retail tests IsPositionIndependent twice (calls at 0x0052EF27 and 0x0052EF39, an inlined helper's own guard);
//   the nested test reproduces it.
#define FABLE_RETAIL_C2DVECTOR
#include "engine/NUISystem_CComponent.h"
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR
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
            position += parent->GetTargetRelativeRenderPosition();
        }
        return C2DVector(position.X, position.Y);
    }
    return position;
}
}
