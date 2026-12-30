// CTCMultiArrow::Init() -- reads the arrows and volleys of the spell's level, lights the bow and plays the sound of the spell
// Leaf: ?Init@CTCMultiArrow@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CC4D0.
// Main callees: CDefinitionManager::GetGlobalIndexFromClassIndex 0x009AD390 and GetDef<CSpecialAbilitiesMultiArrowDef> 0x007CC8E0, the LowerBound of the interface map
//   0x0040F020 and const 0x004365B0 (GetTC and PeekTC are expanded), CTCInventoryAbilities::GetAbilityLevel 0x005EDE93,
//   CThingCreatureBase::MakeNoise 0x00662110, ApplyEffectOnWeapon 0x007CC060, CreateAmmoEffect 0x007CC2B0, CDefClassBase::GetSubDef<CSpecialEffectsDef>,
//   CTCSpecialAbilities::CreateParticleEffect, CDefStringTable::GetString 0x009D49B0, CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CSPECIALABILITIESMULTIARROWDEF
#define FABLE_RETAIL_CTCMULTIARROW_VSLOTS2
#define FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
#define FABLE_RETAIL_CTCMULTIARROW_INIT
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_ACTIVERANGED
#include "fable_string.h"
#include "engine/EHeroAbility.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/C3DVector.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/_quarantine/CSpecialAbilitiesMultiArrowDef.h"
#include "engine/CTCMultiArrow.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CMainGameComponent.h"

void CTCMultiArrow::Init()
{
    CThingCreatureBase* parent = static_cast<CThingCreatureBase*>(ParentThing);
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("SPECIAL_ABILITIES_MULTI_ARROW_DEF", 1);
    CGameDefinitionManager::Get().GetDef(index, &PDef);
    const CTCInventoryAbilities* abilities;
    if (parent->PeekTC(TCI_HERO_ABILITIES, &abilities))
        SpellLevel = abilities->GetAbilityLevel(HERO_ABILITY_MULTI_ARROW);
    NumberOfShots = PDef->NumberOfShots[SpellLevel];
    NumberInVolley = PDef->NumberInVolley[SpellLevel];
    NumOfVolleys = NumberOfShots / NumberInVolley;
    CreateAmmoEffectCount = NumOfVolleys;
    CreateAmmoEffectDelay = CreateAmmoEffectTimer = (long)(CMainGameComponent::GetConstantFPS() * PDef->AmmoEffectCreationDelaySecs);
    parent->MakeNoise("SIMPLE_NOISE");
    const CTCInventoryWeapons* weapons;
    ParentThing->PeekTC(TCI_INVENTORY_WEAPONS, &weapons);
    ApplyEffectOnWeapon(weapons->GetActiveRangedWeapon());
    CreateAmmoEffect();
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect = 0;
    if (PDef->GetSubDef(&effects) && effects->GetEffectFromString("CAST_EFFECT", effect))
        CTCSpecialAbilities::CreateParticleEffect(effect, parent->GetPos());
    CTCSoundPlayer* sound_player;
    if (parent->GetTC(TCI_SOUND_PLAYER, &sound_player))
        sound_player->PlayAttachedCriteria(PDef->CastSound.GetString(), true, false, false, -1);
}
