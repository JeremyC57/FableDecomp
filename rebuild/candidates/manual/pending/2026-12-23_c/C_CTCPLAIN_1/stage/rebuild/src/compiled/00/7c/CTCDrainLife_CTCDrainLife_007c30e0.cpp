// CTCDrainLife::CTCDrainLife(CThing& thing) -- the definition of the ability, the hero's level of it and the delay of the spell in frames
// Leaf: ??0CTCDrainLife@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C30E0, 219 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, CBaseIntelligentPointer::SetPItem 0x00A01B90,
//   CCharString::CCharString 0x0099EBF0, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetGlobalIndexFromClassIndex 0x009AD390,
//   CCharString::~CCharString 0x0099EAE0, GetDef<CSpecialAbilitiesDrainLifeDef> 0x007C3A60, CTCInventoryAbilities::GetAbilityLevel 0x005EDE93, ftol2 0x00BFEA70.
// Class tables: 0x0126E284, 0x01238C6C.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#define FABLE_RETAIL_CTCDRAINLIFE_PASS22
#define FABLE_RETAIL_VT_CTCDRAINLIFE
#include "engine/CThingCreatureBase.h"
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCDrainLife.h"

CTCDrainLife::CTCDrainLife(CThing& thing)
    : CTCBase(thing), SpellLevel(0), PItemRemoved(0), JustReleased(true)
{
    long def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("SPECIAL_ABILITIES_DRAIN_LIFE_DEF", 1);
    CGameDefinitionManager::Get().GetDef(def_index, &PDef);
    const CTCInventoryAbilities* abilities;
    if (ParentThing->PeekTC(&abilities))
        SpellLevel = abilities->GetAbilityLevel(HERO_ABILITY_DRAIN_LIFE_SPELL);
    SpellDelayFrames = (long)(CMainGameComponent::GetConstantFPS() * PDef->SpellDelaySecs);
}
