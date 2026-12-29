// CGameScriptInterface::EntitySetCombatAbility(const CScriptThing& thing, float ability) const -- gives the ability as block percentage chance to the combat component of a live thing
// Leaf: ?EntitySetCombatAbility@CGameScriptInterface@@UBEXABVCScriptThing@@M@Z
// Retail: Fable.exe @ 0x0089AFF0, 90 bytes, `ret 8`. Name: Ego_r.pdb and FableWin.pdb.
// Body: t = thing.GetPThing() (slot 11, +0x2c); if t, not dead (bit 0 of +0x91) and holding the combat interface TCI_COMBAT, 0x30 (bit 16 of
// UsingComponents +0x24), the component from the Components map (LowerBound 0x0040F020, key in the dead `thing` slot)
// gets CTCCombat::SetBlockPercentageChance 0x00734210 (Ego_r.pdb 0x0074B7A0, FableWin.pdb 0x02503D10) for light weapons (WC_LIGHT, 1). No IsValid call.
// Shape: /O2 (16-aligned entry); the GetTC out-pointer form.
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_SETBLOCKPERCENTAGECHANCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_NSCRIPT
#include "engine/CThing.h"
#include "engine/EWeaponClass.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::EntitySetCombatAbility(const CScriptThing& thing, float ability) const
{
    CThing* t = thing.GetPThing();
    if (t && !t->IsDead())
    {
        CTCCombat* tc;
        if (t->GetTC(TCI_COMBAT, &tc))
            tc->SetBlockPercentageChance(ability, WC_LIGHT);
    }
}
