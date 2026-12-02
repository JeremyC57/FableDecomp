// CNavigationInput::operator== compares a route request's destination, movement type and tolerances.
// Leaf: ??8CNavigationInput@@QBE_NABV0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CREATURE_NAV_NEXT_POS_PASS30
#include "engine/EMovementType.h"
#include "engine/campfire_types.h"

namespace {
// Fidelity: scaffolding, not retail. Taking the member's address emits its shared inline definition.
typedef bool (CNavigationInput::*NavigationComparison)(const CNavigationInput&) const;
NavigationComparison ReferenceNavigationComparison() { return &CNavigationInput::operator==; }
}
