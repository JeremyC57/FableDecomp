// CTCCombat::SetMeleeFlourishValid(bool valid) -- counts the flourishes up and announces the first one with a sound; otherwise takes the count back; ends the block counter
// Leaf: ?SetMeleeFlourishValid@CTCCombat@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00733E10, 208 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CThingCreatureBase::GetPHeroCombatDef 0x00663340, CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/ECombatAbilityInterfaceType.h"
#include "engine/EWeaponClass.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"

void CTCCombat::SetMeleeFlourishValid(bool valid)
{
    bool usable = false;
    CDefPointer<const CHeroCombatDef> phero_combat_def = ParentCreature->GetPHeroCombatDef();
    if (!phero_combat_def.IsNull() && phero_combat_def->MeleeFlourishUsable)
        usable = true;
    if (valid && usable) {
        if (++CurrentAbilityIndex == 0) {
            CTCSoundPlayer* ptc_sound;
            if (GetParentThing().GetTC(&ptc_sound))
                ptc_sound->PlayAttachedCriteria("FLOURISH_AVAILABLE", true, true, false, -1);
        }
    } else {
        CurrentAbilityIndex = -1;
    }
    BlockCounterTimer = -1;
}
