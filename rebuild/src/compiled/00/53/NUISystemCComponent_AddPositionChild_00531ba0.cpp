// NUISystem::CComponent::AddPositionChild(CComponent* child) -- add the child to the position-children set, make this its position parent,
// hand it the render zooms, then its parent position and relative parent position (scaled by the zoom unless zoom-independent, offset by
// this component's own parent positions unless position-independent, screen-converted when using relative positions)
// Leaf: ?AddPositionChild@CComponent@NUISystem@@UAEXPAV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00531BA0, 682 bytes, virtual, `ret 4`, 8-byte aligned frame. Ego_r + FableWin name sets.
// Port onto engine/NUISystem_CComponent.h (DEF23 v6 form): the set insert is the STLport _Rb_tree::insert_unique 0x00535240 with its
// _M_insert body visible and noinline (FABLE_RETAIL_STLP_TREE_MINSERT_NOINLINE + _MAP_ORIGINAL_INSERT_BODY: VC7.1 then keeps `child` in a
// register across the calls), CUIScreenUnitConverter::ConvertVector 0x0052E580, the child's virtual setters by their header slots.
// The two unscaled offsets use C2DVector's operator+ in the FABLE_RETAIL_C2DVECTOR_ADD_Y_FIRST_COPY_RHS_X form (Y summed first, then
// the right-hand X): ParentPosition + Position reads Position first in both components (0x00531CFA) and ConvertVector(Position) +
// RelativeParentPosition reads the returned temporary in place, Y first (0x00531D83); the third offset is the explicit sum (0x00531DEC).
#include "fable_compiler.h"
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MINSERT_NOINLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_C2DVECTOR_ADD_Y_FIRST_COPY_RHS_X
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CUIScreenUnitConverter.h"
using namespace NUISystem;
void CComponent::AddPositionChild(CComponent* child)
{
    PositionChildren.insert(child);
    child->SetPositionParent(this);
    child->SetParentZoom(RenderZoom);
    child->SetRelativeParentZoom(RelativeRenderZoom);
    if (IsPositionIndependent()) {
        if (IsZoomIndependent()) {
            child->SetParentPosition(Position);
        } else {
            C2DVector position = Position;
            position *= ParentZoom;
            child->SetParentPosition(position);
        }
        if (IsUsingRelativePosition()) {
            if (IsZoomIndependent()) {
                C2DVector screen = CUIScreenUnitConverter::ConvertVector(Position);
                child->SetRelativeParentPosition(screen);
            } else {
                C2DVector screen = CUIScreenUnitConverter::ConvertVector(Position);
                screen *= RelativeParentZoom;
                child->SetRelativeParentPosition(screen);
            }
        } else {
            if (IsZoomIndependent()) {
                child->SetRelativeParentPosition(Position);
            } else {
                C2DVector position = Position;
                position *= RelativeParentZoom;
                child->SetRelativeParentPosition(position);
            }
        }
    } else {
        if (IsZoomIndependent()) {
            C2DVector position = ParentPosition + Position;
            child->SetParentPosition(position);
        } else {
            C2DVector position = Position;
            position *= ParentZoom;
            position += ParentPosition;
            child->SetParentPosition(position);
        }
        if (IsUsingRelativePosition()) {
            if (IsZoomIndependent()) {
                C2DVector screen = CUIScreenUnitConverter::ConvertVector(Position) + RelativeParentPosition;
                child->SetRelativeParentPosition(screen);
            } else {
                C2DVector screen = CUIScreenUnitConverter::ConvertVector(Position);
                screen *= RelativeParentZoom;
                screen += RelativeParentPosition;
                child->SetRelativeParentPosition(screen);
            }
        } else {
            if (IsZoomIndependent()) {
                C2DVector position(RelativeParentPosition.X + Position.X, RelativeParentPosition.Y + Position.Y);
                child->SetRelativeParentPosition(position);
            } else {
                C2DVector position = Position;
                position *= RelativeParentZoom;
                position += RelativeParentPosition;
                child->SetRelativeParentPosition(position);
            }
        }
    }
}
