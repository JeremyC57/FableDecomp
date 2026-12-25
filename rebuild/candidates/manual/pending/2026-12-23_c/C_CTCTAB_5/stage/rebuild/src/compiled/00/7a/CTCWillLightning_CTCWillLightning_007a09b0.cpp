// CTCWillLightning::CTCWillLightning(CThing& parent) -- the will-lightning component: marks the ability as the current one, fetches its def, plays the start sound, reads the effect names, sets the player and the level, and the first state
// Leaf: ??0CTCWillLightning@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A09B0, `ret 4`; vtable 0x0126C724.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_DIVINE_WRATH_CTOR_PASS28
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWILLBUTTONHELPERTIMER_SETAICASTING
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_FRAMEUPDATE
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_ACTIVATE_PASS26
#define FABLE_RETAIL_VT_CTCWILLLIGHTNING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCHeroStats.h"
#include "engine/CSpecialAbilitiesLightningSpellDef.h"
#include "engine/CTCWillLightning.h"

extern unsigned long g_InvalidSoundHandle;             // 0x0129D25C

CTCWillLightning::CTCWillLightning(CThing& parent)
    : CTCBase(parent), WeaponState(0), LeftHandAnim(true), PItemRemoved(0), PrimaryHandEffect(0), SecondaryHandEffect(0),
      m_tTimer(HERO_ABILITY_LIGHTNING_SPELL, GetParentThing()), StartCostingStamina(false), LoopingSound(g_InvalidSoundHandle),
      m_OnhitEveryFrame(0), m_CombatMultiplierTimer(0)
{
    CTCSpecialAbilities* special_abilities;
    if (GetParentThing().GetTC(&special_abilities))
        special_abilities->LockAbilitiyMutex(HERO_ABILITY_LIGHTNING_SPELL);
    InitSound = g_InvalidSoundHandle;
    long def_index;
    {
        CCharString def_name("SPECIAL_ABILITIES_LIGHTNING_SPELL_DEF");
        def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(def_name, 1);
    }
    CGameDefinitionManager::Get().GetDef(def_index, &m_lspDef);
    CTCSoundPlayer* sound_player;
    if (GetParentThing().GetTC(&sound_player))
        sound_player->PlayAttachedCriteria(m_lspDef->InitSound.GetString(), false, false, false, -1);
    CDefPointer<const CSpecialEffectsDef> special_effects;
    if (m_lspDef->GetSubDef(&special_effects)) {
        special_effects->GetEffectFromString("LIGHTNING_BEAM_LARGE_EFFECT", CLightningBeam::g_nLargeLightningEffect);
        special_effects->GetEffectFromString("LIGHTNING_BEAM_EFFECT", CLightningBeam::g_nLightningEffect);
        special_effects->GetEffectFromString("LIGHTNING_HAND_EFFECT", PrimaryHandEffect);
        special_effects->GetEffectFromString("LIGHTNING_HAND_EFFECT_NO_LIGHT", SecondaryHandEffect);
    }
    m_cbpPlayer = CIntelligentPointer<CThingCreatureBase>(static_cast<CThingCreatureBase*>(&GetParentThing()));
    long level = 0;
    const CTCInventoryAbilities* inventory_abilities;
    if (m_cbpPlayer->PeekTC(&inventory_abilities))
        level = inventory_abilities->GetAbilityLevel(HERO_ABILITY_LIGHTNING_SPELL);
    SetLevel(level);
    if (GetParentThing().GetType() == 1)
        m_tTimer.SetAICasting();
    CTCHeroStats* hero_stats;
    if (m_cbpPlayer->GetTC(&hero_stats) && hero_stats->GetStamina() <= 0) {
        m_lsState = DEAD;
    } else {
        m_lsState = ACTIVATING;
        m_fTime = 0.0f;
        m_fTimeBase = 0.0f;
        m_bPlayedSound = false;
    }
    BeamsInitialised = false;
    m_CombatMultiplierTimer = (long)(CMainGameComponent::GetConstantFPS() * m_lspDef->CombatMultiplierIncreaseTime);
    CGameDefinitionManager::Get();
}
