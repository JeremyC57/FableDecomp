// CThingFilter_CanBeHitByEpicSpell::operator()(const CThing&) const -- false for a creature in one of Briar Rose's modes MODE_BRIAR_ROSE_INVULNERABLE and MODE_BRIAR_ROSE_INTANGIBLE
// Leaf: ??RCThingFilter_CanBeHitByEpicSpell@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A8D30, length 87 bytes. Name: Ego_r.pdb.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x004365B0, CTCCreatureModeManager::GetCurrentMode 0x0073A6E0, the mode's GetType (slot 1).
// Shape: the test is `== 0x41 || == 0x40` with one `return false`; the way out with true is shared with the case without the component.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CThingFilter_CanBeHitByEpicSpell.h"

bool CThingFilter_CanBeHitByEpicSpell::operator()(const CThing& test_thing) const
{
    const CTCCreatureModeManager* mode_manager;
    if (test_thing.PeekTC(&mode_manager)) {
        NCreatureMode::EMode mode = mode_manager->GetCurrentMode().GetType();
        if (mode == NCreatureMode::MODE_BRIAR_ROSE_INTANGIBLE || mode == NCreatureMode::MODE_BRIAR_ROSE_INVULNERABLE)
            return false;
    }
    return true;
}
