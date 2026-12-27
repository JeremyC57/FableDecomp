// CCreatureAction_PlayCombatAnimationWithLooking::Clone() -- new CCreatureAction_PlayCombatAnimationWithLooking(*this) with the implicit copy constructors inlined
// Leaf: ?Clone@CCreatureAction_PlayCombatAnimationWithLooking@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B88A0, length 89 bytes.
// Callees: operator new @ 0x00BFEA1A (0x118 bytes, null-checked), CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0.
// Shape: the base CCreatureAction_PlayCombatAnimation's implicit copy constructor is inlined (base copy out of line, its vtable 0x0127A604,
// the three flag bytes at +0x114..+0x116 copied one register each), then this class's vtable 0x0127A74C replaces it. sizeof = 0x118: no own data.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_PLAY_COMBAT_ANIMATION_ENTRY
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATIONWITHLOOKING_RTTI_DECLS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATIONWITHLOOKING_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_PlayCombatAnimationWithLooking.h"
CCreatureActionBase* CCreatureAction_PlayCombatAnimationWithLooking::Clone() const
{
    return new CCreatureAction_PlayCombatAnimationWithLooking(*this);
}
