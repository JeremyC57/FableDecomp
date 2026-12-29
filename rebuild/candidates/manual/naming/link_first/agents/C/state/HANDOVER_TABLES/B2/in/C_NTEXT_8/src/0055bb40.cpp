// NUISystem::CHoverable::GIsAnyAlreadyHovered(C2DBoxI& mouse, CComponent* component) -- whether some component already in the global hovered list claims the mouse box against component: when both are clickable, one under the mouse whose render layer is not above component's; otherwise one under the mouse in the same render layer
// Leaf: ?GIsAnyAlreadyHovered@CHoverable@NUISystem@@KI_NAAVC2DBoxI@@PAVCComponent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055BB40, 164 bytes (176 with padding), plain `ret` (Ego_r.pdb
//   `?GIsAnyAlreadyHovered@CHoverable@NUISystem@@KI_NAAVC2DBoxI@@PAVCComponent@2@@Z`: protected static __fastcall, the
//   box in ecx, the component in edx).
// Callees: component virtual slots 132 IsClickable (+0x210), 142 IsHovered(C2DBoxI&) const (+0x238), 129 GetRenderLayer
//   (+0x204), names of engine/NUISystem_CComponent.h (PDB).
// Callers: CHoverable::UpdateHovering 0x0055BF10 (call 0x0055C037, landed).
// Label: catalogued as "GIsAnyAlreadyHovered" (unscoped); Ego_r.pdb scopes it to CHoverable.
// Data: CHoverable::GAlreadyHovered 0x013B8AD4 (STLport list<CHoverable*>, the sentinel pointer only; landed static
//   initialiser 0x0121A6D0).
// Shape: the list's begin is read through the global once, the end re-read from it after every pass (the virtual calls
//   may change it); `component->GetRenderLayer() >= hovered->GetRenderLayer()` (and the `==` form) -- VC7.1 calls the
//   right operand first and compares `cmp component, hovered`; writing `hovered <= component` swaps the cmp operands.
#define FABLE_RETAIL_CHOVERABLE_ISANYALREADYHOVERED_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/C2DBoxI.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {

bool __fastcall CHoverable::GIsAnyAlreadyHovered(C2DBoxI& mouse, CComponent* component)
{
    for (std::list<CHoverable*>::iterator it = GAlreadyHovered.begin(); it != GAlreadyHovered.end(); ++it) {
        CHoverable* hovered = *it;
        if (hovered->IsClickable() && component->IsClickable()) {
            if (hovered->IsHovered(mouse) && component->GetRenderLayer() >= hovered->GetRenderLayer())
                return true;
        }
        else {
            if (hovered->IsHovered(mouse) && component->GetRenderLayer() == hovered->GetRenderLayer())
                return true;
        }
    }
    return false;
}
}
