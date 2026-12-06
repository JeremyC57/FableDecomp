// NUISystem::CComponent::CanScroll(bool, C2DBoxF&) -- the children's scroll answer of largest magnitude (0 with no children)
// Leaf: ?CanScroll@CComponent@NUISystem@@UAEM_NAAVC2DBoxF@@@Z
// Retail 0x00530690, 130 bytes. CComponent vftable slot 88 (Ego_r + FableWin). Calls each child's CanScroll (slot 88, +0x160) over
// Children (+0xB0); keeps the answer when fabs(answer) > fabs(kept).
// PRIORITY def20 (DEF19): was a row-local global-namespace model; now the shared engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
#include <math.h>
float NUISystem::CComponent::CanScroll(bool horizontal, C2DBoxF& box)
{
    float result = 0.0f;
    for (unsigned long i = 0; i < Children.size(); ++i) {
        float amount = Children[i]->CanScroll(horizontal, box);
        if ((float)fabs(amount) > (float)fabs(result))
            result = amount;
    }
    return result;
}
