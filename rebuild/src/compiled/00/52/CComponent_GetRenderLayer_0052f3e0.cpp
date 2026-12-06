// NUISystem::CComponent::GetRenderLayer() const -- the component's layer, offset by the parent's render layer unless it is independent
// Leaf: ?GetRenderLayer@CComponent@NUISystem@@UBEJXZ
// Retail 0x0052F3E0. CComponent vftable slot 129 (Ego_r + FableWin). Calls IsIndependent (slot 101, +0x194), IsLayerIndependent (slot
// 104, +0x1A0), and the parent's GetRenderLayer (slot 129); PParent +0xC8, Layer (char) +0x12F.
// PRIORITY def20 (DEF19): was a row-local model (`CComponent_Retail::GetRenderLayer()` with the made-up slot names
//   IsRenderLayerAbsolute / IsRenderLayerDetached); now the shared engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
long NUISystem::CComponent::GetRenderLayer() const
{
    if (!IsIndependent() && !IsLayerIndependent() && PParent)
        return PParent->GetRenderLayer() + Layer;
    return Layer;
}
