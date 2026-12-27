// CTCHeroExperience::GetNextFlourishLevel() const -- the multiplier at which the next flourish comes
// Leaf: ?GetNextFlourishLevel@CTCHeroExperience@@ABEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D74B0, 146 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: GetNextExperienceFallbackMultiplier 0x006D7430, __ftol2.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_GETPHEROCOMBATDEF
#define FABLE_RETAIL_CTCHEROEXPERIENCE_PICKUP_MULTIPLIER
#include "engine/CMainGameComponent.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CTCHeroExperience.h"

long CTCHeroExperience::GetNextFlourishLevel() const
{
    if (GetPHeroCombatDef()->MeleeFlourishValidOnMultiplierLevelIncrease) {
        CDefPointer<const CHeroCombatDef> combatDef = GetPHeroCombatDef();
        long level = GetExperiencePickUpMultiplier();
        return (level / GetPHeroCombatDef()->MeleeFlourishNumMultiplierLevelsPerFlourish + 1) * combatDef->MeleeFlourishNumMultiplierLevelsPerFlourish;
    }
    return GetNextExperienceFallbackMultiplier();
}
