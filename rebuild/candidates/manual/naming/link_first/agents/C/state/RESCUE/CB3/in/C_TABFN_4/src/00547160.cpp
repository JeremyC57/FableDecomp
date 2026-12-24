// NUISystem::CScrollingComponent::Initialise() -- the changing-state base's Initialise, then state 3 gets the vertical offset that lies beyond the lowest child
// Leaf: ?Initialise@CScrollingComponent@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00547160, 217 bytes, `ret` at 0x00547238; slot 43 of the class table 0x012482CC.
// Name: Ego_r.pdb and FableWin.pdb; members States (+0x24) and Children (+0xb0) from the shared headers.
// Callees: CChangingStateComponent::Initialise @ 0x0052C730, STLport map<unsigned long, CUIState>::operator[] @ 0x0042D5B1, and the child's
// virtuals GetCurrentState (slot 50) and GetSize (slot 23).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_CSCROLLINGCOMPONENT_VTABLE
#include "stlport/fable_map.h"
#include "engine/NUISystem_CScrollingComponent.h"

void NUISystem::CScrollingComponent::Initialise()
{
    CChangingStateComponent::Initialise();
    float maximum = 0.0f;
    unsigned long lowest = 0;
    for (unsigned long i = 0; i < Children.size(); ++i) {
        if (Children[i]->GetCurrentState()->Position.Y > maximum) {
            maximum = Children[i]->GetCurrentState()->Position.Y;
            lowest = i;
        }
    }
    States[3].Position.Y = lowest < Children.size() ? -maximum - Children[lowest]->GetSize().Y : -maximum;
}
