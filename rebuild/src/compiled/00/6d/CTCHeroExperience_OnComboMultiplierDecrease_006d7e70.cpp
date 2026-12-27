// CTCHeroExperience::OnComboMultiplierDecrease() -- the flourish is lost
// Leaf: ?OnComboMultiplierDecrease@CTCHeroExperience@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D7E70, 80 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CTCCombat::SetMeleeFlourishValid 0x00733E10, CVectorMap::lower_bound 0x0040F020.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MULTISTRIKE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_COMBODECREASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MULTIMAP_CONSTFIND
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/ECombatAbilityInterfaceType.h"
#include "engine/EWeaponClass.h"
#include "engine/CHitParameters.h"
#include "engine/CTCCombat.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::OnComboMultiplierDecrease()
{
    CTCCombat* combat;
    GetParentThing().GetTC(TCI_COMBAT, &combat);
    combat->SetMeleeFlourishValid(false);
}
