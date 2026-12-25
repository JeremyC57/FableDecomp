// NUISystem::CScrollingComponent::Initialise() -- initialise the changing-state base and set state 3's vertical offset beyond the lowest child
// Leaf: ?Initialise@CScrollingComponent@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00547160, 217 bytes.
// Identity: slot 43 of the NUISystem::CScrollingComponent vtable 0x012482CC, and in no other table; Ego_r.pdb / FableWin.pdb
//   ?Initialise@CScrollingComponent@NUISystem@@UAEXXZ.
// Callees: CChangingStateComponent::Initialise() 0x0052C730, map<unsigned long, NUISystem::CUIState>::operator[] 0x0042D5B1, and on the children the virtuals
//   GetCurrentState (slot 50) and GetSize (slot 23).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_CSCROLLINGCOMPONENT_OVERRIDES
#include "engine/NUISystem_CScrollingComponent.h"
namespace NUISystem {
void CScrollingComponent::Initialise()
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
}
